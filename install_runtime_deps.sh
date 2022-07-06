#!/bin/bash

function get_lsb_name() {
    eval "$(grep /etc/os-release  -e "^ID=")"
    echo "$ID"
}

function get_lsb_ver() {
    eval "$(grep /etc/os-release -e "^VERSION_ID=")"
    echo "$VERSION_ID"
}


lsb_name=$(get_lsb_name)
lsb_ver=$(get_lsb_ver)
echo "lsb_release: $lsb_name $lsb_ver"


function install_ubuntu() {
    echo "======install ubuntu======"

    apt update && apt install -y \
        libevent-2.1-7 \
        libboost-filesystem1.67.0 \
        libboost-regex1.67.0 \
        libboost-stacktrace1.67.0 \
        libboost-system1.67.0 \
        libpython3.7

    case "$(uname -m)" in
        x86_64)
        ;;
        aarch64)
        ;;
        armv7l)
        ;;
        *)
            echo "unsupported platform: $(uname -m)"
        ;;
    esac
}

function install_debian() {
    echo "======install debian======"

    apt update && apt install -y \
        libevent-2.1.6 \
        libboost-filesystem1.67.0 \
        libboost-regex1.67.0 \
        libboost-stacktrace1.67.0 \
        libboost-system1.67.0 \
        libpython3.7

    case "$(uname -m)" in
        x86_64)
        ;;
        aarch64)
        ;;
        armv7l)
        ;;
        *)
            echo "unsupported platform: $(uname -m)"
        ;;
    esac
}


case "${lsb_name}" in
    ubuntu)
        install_ubuntu
    ;;
    debian)
        install_debian
    ;;
    *)
        echo "unsupported lsb name"
        exit 1
    ;;
esac


echo "======install finished====="
