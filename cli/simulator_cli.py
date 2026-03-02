#!/usr/bin/python3
import os
import sys
import unicodedata

import requests
from cmd import Cmd

from urllib.parse import quote_plus

# 每列默认显示宽度（中文字符占2列）
COL_WIDTHS = {"变量名": 16, "值": 24, "表达式": 48, "字段": 16, "Provider": 20, "Type": 12, "变量数": 8}

# 分隔符占用宽度
SEP_WIDTH = 3  # " | "


def _terminal_width() -> int:
    """获取终端宽度，失败时返回 80"""
    try:
        return os.get_terminal_size().columns
    except OSError:
        return 80


def _to_str(v) -> str:
    """将值转为可读字符串"""
    if v is None:
        return "null"
    if isinstance(v, bool):
        return "true" if v else "false"
    return str(v)


def _display_width(s: str) -> int:
    """获取字符串在终端中的显示宽度（中文等全角字符占2列）"""
    w = 0
    for c in s:
        if unicodedata.east_asian_width(c) in ("F", "W"):
            w += 2
        else:
            w += 1
    return w


def _pad_cell(s: str, width: int) -> str:
    """将单元格内容填充到指定显示宽度（中文等全角字符占2列）"""
    s = _to_str(s)
    dw = _display_width(s)
    if dw > width:
        cur, out = 0, []
        for c in s:
            add = 2 if unicodedata.east_asian_width(c) in ("F", "W") else 1
            if cur + add > width:
                break
            cur += add
            out.append(c)
        return "".join(out)
    return s + " " * (width - dw)


def _format_table(rows: list, headers: list, col_widths: list = None) -> str:
    """将行数据格式化为表格，每列固定宽度。若 col_widths 为 None 则按终端宽度分配表达式列"""
    if not rows:
        return ""
    n = len(headers)
    if col_widths is None:
        col_widths = [COL_WIDTHS.get(h, 12) for h in headers]
    if "表达式" in headers and len(col_widths) == len(headers):
        tw = _terminal_width()
        fixed = sum(COL_WIDTHS.get(h, 12) for h in headers if h != "表达式") + SEP_WIDTH * (n - 1)
        expr_idx = headers.index("表达式")
        expr_width = max(20, tw - fixed)
        col_widths = list(col_widths)
        col_widths[expr_idx] = expr_width
    col_widths = col_widths[:n]
    sep = "-+-".join("-" * w for w in col_widths)
    lines = []
    header_row = " | ".join(_pad_cell(h, col_widths[i]) for i, h in enumerate(headers))
    lines.append(header_row)
    lines.append(sep)
    for row in rows:
        cells = [_pad_cell(row[i] if i < len(row) else "", col_widths[i]) for i in range(n)]
        lines.append(" | ".join(cells))
    return "\n".join(lines)


def format_output(func_name: str, args: tuple, result: dict) -> str:
    """根据函数和结果生成表格化输出"""
    code = result.get("code", 0)
    if code != 200:
        return _format_table([["code", code], ["error", result.get("error", "")]], ["字段", "值"])

    body = result.get("body")
    if body is None:
        return "OK"

    if func_name == "get_providers":
        if not args:
            if isinstance(body, dict) and body:
                rows = [[name, body.get(name, {}).get("type", ""), len(body.get(name, {}).get("data", {}))] for name in body]
                return _format_table(rows, ["Provider", "Type", "变量数"])
        provider_data = body.get("data", {}) if isinstance(body, dict) else {}
        expr_data = body.get("expr", {}) if isinstance(body, dict) else {}
        if expr_data:
            rows = [[k, v, expr_data.get(k, "").replace("\n", " ")] for k, v in provider_data.items()]
            return _format_table(rows, ["变量名", "值", "表达式"])
        rows = [[k, v] for k, v in provider_data.items()]
        return _format_table(rows, ["变量名", "值"])

    if func_name == "get_providers_key":
        key = args[1] if len(args) >= 2 else "value"
        val = body.get("data", body)
        return _format_table([[key, val]], ["变量名", "值"])

    if func_name == "get_acceptors":
        if isinstance(body, list) and body:
            keys = list(body[0].keys()) if isinstance(body[0], dict) else ["id", "type", "listen"]
            rows = []
            for item in body:
                if isinstance(item, dict):
                    rows.append([item.get(k, "") for k in keys])
                else:
                    rows.append([str(item)])
            return _format_table(rows, keys)
        return _format_table([[k, v] for k, v in (body if isinstance(body, dict) else {"data": body}).items()], ["字段", "值"])

    if func_name == "get_sessions":
        if isinstance(body, list) and body:
            keys = list(body[0].keys()) if isinstance(body[0], dict) else ["id", "acceptor"]
            rows = [[item.get(k, "") for k in keys] for item in body if isinstance(item, dict)]
            return _format_table(rows, keys)
        if isinstance(body, dict):
            return _format_table([[k, v] for k, v in body.items()], ["字段", "值"])
        return str(body)

    if isinstance(body, dict):
        if "data" in body and len(body) == 1:
            return _format_table([["value", body["data"]]], ["字段", "值"])
        return _format_table([[k, v] for k, v in body.items()], ["字段", "值"])
    return str(body)


def response_to_json(response: requests.Response) -> dict:
    try:
        return response.json()
    except ValueError:
        return {"code": response.status_code, "error": response.headers.get("EXCEPTION_WHAT")}


class SimulatorCli:
    class Requests:
        def __init__(self, conf: dict):
            self.conf = conf or {
                "timeout": 2000,
                "proxies": {
                    "http": "",
                    "https": ""
                }
            }

        def get(self, url: str, **kwargs):
            return requests.get(url, **kwargs, **self.conf)

        def put(self, url: str, **kwargs):
            return requests.put(url, **kwargs, **self.conf)

        def post(self, url: str, **kwargs):
            return requests.post(url, **kwargs, **self.conf)

        def delete(self, url: str, **kwargs):
            return requests.delete(url, **kwargs, **self.conf)

    def __init__(self, url: str, conf: dict = None):
        self.url = url
        self.requests = self.Requests(conf)

    def make_url(self, interface: str, *args) -> str:
        encoded = self.url + "/" + interface
        for index in range(len(args)):
            encoded += "/"
            encoded += quote_plus(args[index])
        return encoded

    def get_acceptors(self) -> dict:
        return response_to_json(self.requests.get(self.make_url("acceptors")))

    def get_sessions(self, id: str = None) -> dict:
        if id is None:
            return response_to_json(self.requests.get(self.make_url("sessions")))
        else:
            return response_to_json(self.requests.get(self.make_url("sessions", id)))

    def get_providers(self, provider: str = None) -> dict:
        if provider is None:
            return response_to_json(self.requests.get(self.make_url("providers")))
        else:
            return response_to_json(self.requests.get(self.make_url("providers", provider)))

    def get_providers_key(self, provider: str, key: str) -> dict:
        return response_to_json(self.requests.get(self.make_url("providers", provider, key)))

    def put_providers(self, provider: str, data: dict) -> dict:
        return response_to_json(self.requests.put(self.make_url("providers", provider), json={"data": data}))

    def put_providers_key(self, provider: str, key: str, value) -> dict:
        return response_to_json(
            self.requests.put(self.make_url("providers", provider, key), json={"data": value}))

    def delete_providers(self, provider: str) -> dict:
        return response_to_json(self.requests.delete(self.make_url("providers", provider)))

    def delete_providers_key(self, provider: str, key: str) -> dict:
        return response_to_json(self.requests.delete(self.make_url("providers", provider, key)))

    def delete_sessions(self, id: str) -> dict:
        return response_to_json(self.requests.delete(self.make_url("sessions", id)))

    def post_providers(self, provider: str, type: str, data: dict) -> dict:
        return response_to_json(self.requests.post(self.make_url("providers", provider),
                                                   json={"type": type, "data": data}))

    def post_providers_key(self, provider: str, key: str, value) -> dict:
        return response_to_json(self.requests.post(self.make_url("providers", provider, key),
                                                   json={"data": value}))

    def post_action_session(self, id: str, action: str) -> dict:
        return response_to_json(self.requests.post(self.make_url("actions", "sessions", id), json={"action": action}))


class ConsoleCli(Cmd, SimulatorCli):
    def __init__(self, url: str):
        Cmd.__init__(self)
        SimulatorCli.__init__(self, url)

    def call(self, args: list) -> bool:
        func_name = args[0]
        f = getattr(self, func_name, None)
        if f is None:
            print('unsupported function: ' + func_name)
            usage()
            exit(1)

        result = f(*args[1:])
        print(format_output(func_name, tuple(args[1:]), result))
        return result.get("code", 0) == 200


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
