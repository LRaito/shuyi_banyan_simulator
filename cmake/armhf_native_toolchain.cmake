# 直接在板子上编译使用该工具链文件
# cmake -H. -Bbuild_arm -DCMAKE_TOOLCHAIN_FILE=cmake/armhf_native_toolchain.cmake

set(triple arm-linux-gnueabihf)
set(ENV{PKG_CONFIG_PATH} "$ENV{PKG_CONFIG_PATH}:/usr/lib/pkgconfig:/usr/lib/${triple}/pkgconfig:/usr/share/pkgconfig")

# suppress the warnning of nlohamnn/json
set(CMAKE_CXX_FLAGS -Wno-psabi)
