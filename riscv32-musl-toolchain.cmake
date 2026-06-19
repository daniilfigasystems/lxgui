set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR riscv32)

set(TOOLCHAIN_PATH "/home/daniil/lfsrv/riscv32-linux-musl-cross")

set(CMAKE_C_COMPILER "${TOOLCHAIN_PATH}/bin/riscv32-linux-musl-gcc")
set(CMAKE_CXX_COMPILER "${TOOLCHAIN_PATH}/bin/riscv32-linux-musl-g++")

set(CMAKE_FIND_ROOT_PATH "${TOOLCHAIN_PATH}/riscv32-linux-musl")

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)

set(CMAKE_C_FLAGS "-march=rv32ima -mabi=ilp32" CACHE STRING "" FORCE)
set(CMAKE_CXX_FLAGS "-march=rv32ima -mabi=ilp32" CACHE STRING "" FORCE)

