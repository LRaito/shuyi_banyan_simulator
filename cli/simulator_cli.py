#!/usr/bin/python3
import sys

import requests
from cmd import Cmd

from urllib.parse import quote_plus


def response_to_json(response: requests.Response) -> dict:
    try:
        return response.json()
    except ValueError:
        return {"code": response.status_code, "error": response.headers.get("EXCEPTION_WHAT")}


class SimulatorCli:
    def __init__(self, url: str):
        self.url = url

    def make_url(self, interface: str, *args) -> str:
        encoded = self.url + "/" + interface
        for index in range(len(args)):
            encoded += "/"
            encoded += quote_plus(args[index])
        return encoded

    def get_acceptors(self) -> dict:
        return response_to_json(requests.get(self.make_url("acceptors")))

    def get_sessions(self, id: str = None) -> dict:
        if id is None:
            return response_to_json(requests.get(self.make_url("sessions")))
        else:
            return response_to_json(requests.get(self.make_url("sessions", id)))

    def get_providers(self, provider: str = None) -> dict:
        if provider is None:
            return response_to_json(requests.get(self.make_url("providers")))
        else:
            return response_to_json(requests.get(self.make_url("providers", provider)))

    def get_providers_key(self, provider: str, key: str) -> dict:
        return response_to_json(requests.get(self.make_url("providers", provider, key)))

    def put_providers(self, provider: str, data: dict) -> dict:
        return response_to_json(requests.put(self.make_url("providers", provider), json={"data": data}))

    def put_providers_key(self, provider: str, key: str, value) -> dict:
        return response_to_json(
            requests.put(self.make_url("providers", provider, key), json={"data": value}))

    def delete_providers(self, provider: str) -> dict:
        return response_to_json(requests.delete(self.make_url("providers", provider)))

    def delete_providers_key(self, provider: str, key: str) -> dict:
        return response_to_json(requests.delete(self.make_url("providers", provider, key)))

    def delete_sessions(self, id: str) -> dict:
        return response_to_json(requests.delete(self.make_url("sessions", id)))

    def post_providers(self, provider: str, type: str, data: dict) -> dict:
        return response_to_json(requests.post(self.make_url("providers", provider),
                                              json={"type": type, "data": data}))

    def post_providers_key(self, provider: str, key: str, value) -> dict:
        return response_to_json(requests.post(self.make_url("providers", provider, key),
                                              json={"data": value}))

    def post_action_session(self, id: str, action: str) -> dict:
        return response_to_json(requests.post(self.make_url("actions", "sessions", id), json={"action": action}))


class ConsoleCli(Cmd, SimulatorCli):
    def __init__(self, url: str):
        Cmd.__init__(self)
        SimulatorCli.__init__(self, url)

    def call(self, args: list) -> bool:
        f = getattr(self, args[0], None)
        if f is None:
            print('unsupported function: ' + args[0])
            usage()
            exit(1)

        result = f(*args[1:])
        print(result)
        return result["code"] == 200


def usage():
    print('''
Usage: python3 simulator_cli.py http://127.0.0.1:6340 function <args...>
function:
    get_acceptors
    get_sessions ?id
    get_providers ?provider
    get_providers_key provider key
    delete_sessions id
    ''')


if __name__ == "__main__":

    if len(sys.argv) < 3:
        usage()
        exit(1)

    cli = ConsoleCli(sys.argv[1])
    success = cli.call(sys.argv[2:])

    if success:
        exit(0)
    else:
        exit(1)
