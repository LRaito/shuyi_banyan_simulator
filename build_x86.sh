#!/bin/bash

dpkg -l | grep -q g++-7
if [ $? -ne 0 ]; then
  echo "compiler is not installed, start download..."
  sudo apt update && sudo apt install -y g++-7
  if [ $? -ne 0]; then
    echo "install failed"; exit 1
  fi
  echo "install successed"
fi


# old cmake
cmake -H. -Bbuild_x86 -DCMAKE_TOOLCHAIN_FILE=cmake/gcc7_toolchain.cmake -DCMAKE_BUILD_TYPE=Release \
    && cd build_x86 \
    && make -j $(cat /proc/cpuinfo | grep processor | wc -l) \
    && cpack

