#!/bin/bash

if [ $# -lt 1 ]; then
  echo "Usage: $0 <sysroot> [args] ..."
  exit 1
fi

dpkg -l | grep -q g++-8-arm-linux-gnueabihf
if [ $? -ne 0 ]; then
  echo "cross compiler is not installed, start download..."
  sudo apt update && sudo apt install -y g++-8-arm-linux-gnueabihf
  if [ $? -ne 0]; then
    echo "install failed"; exit 1
  fi
  echo "install successed"
fi


# old cmake
cmake -H. -Bbuild_arm -DCMAKE_TOOLCHAIN_FILE=cmake/armhf_toolchain.cmake -DCMAKE_SYSROOT=$@ \
    && cd build_arm \
    && make -j $(cat /proc/cpuinfo | grep processor | wc -l) \
    && cpack

# new cmake
# cmake -S. -Bbuild_arm -DCMAKE_TOOLCHAIN_FILE=cmake/armhf_toolchain.cmake -DCMAKE_SYSROOT=$@ \
#     && cmake --build build_arm -j $(cat /proc/cpuinfo | grep processor | wc -l) \
#     && cmake --build build_arm --target package
