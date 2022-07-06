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

    sudo apt update && sudo apt install -y \
        build-essential \
        pkg-config \
        cmake \
        libpython3.7-dev \
        libssl-dev \
        libevent-dev \
        libboost-all-dev

    case "$(uname -m)" in
        x86_64)
        ;;
        aarch64)
        ;;
        *)
            echo "unsupported platform: $(uname -m)"
        ;;
    esac

    case "${lsb_ver}" in
        18.04)
            echo "=====install ubuntu 18.04======"
        ;;
        20.04)
            echo "=====install ubuntu 20.04======"
        ;;
        *)
            echo "unsupported lsb version"
            exit 1
        ;;
    esac
}

function install_debian() {
    echo "======install debian======"

    sudo apt update && sudo apt install -y \
        build-essential \
        pkg-config \
        cmake \
        libpython3.7-dev \
        libssl-dev \
        libevent-dev \
        libboost-all-dev


    case "$(uname -m)" in
        x86_64)
        ;;
        armv7l)
        ;;
        *)
            echo "unsupported platform: $(uname -m)"
        ;;
    esac

    case "${lsb_ver}" in
        11)
            echo "=====install debian 11======"
        ;;
        10)
            echo "=====install debian 10======"
        ;;
        *)
            echo "unsupported lsb version"
            exit 1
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
