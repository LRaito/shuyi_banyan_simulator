#!/bin/bash

function pull_error() {
    cat <<EOF

pull failed!
you must add follow lines to /etc/docker/daemon.json

    "insecure-registries": [
        "193.169.200.220:5000"
    ]

EOF
    exit 1
}


IMAGE="192.168.129.220:5000/banyan_build_arm:debian10"

if ! which docker &>/dev/null; then
    echo "Please install docker, see: https://docs.docker.com/engine/install/"
    exit 1
fi

if [ $# -ne 0 ]; then
    case $1 in
        update ) docker pull $IMAGE || pull_error ; shift;;
    esac
fi

# build in docker
docker run -it --rm \
    -v $PWD:/project \
    -u $(id -u ${USER}):$(id -g ${USER}) \
    $IMAGE \
    ./build_arm.sh /sysroot $@

if [ $? -eq 125 ]; then
    pull_error
fi
