cmake_minimum_required(VERSION 3.15)
project(lvgl_riscv_app C)

# Set C standard matching modern musl toolchains
set(CMAKE_C_STANDARD 99)

# 1. Add LVGL source directory
# Assumes the LVGL library source folder is located in your project directory
add_subdirectory(lvgl)

# 2. Define your executable application
add_executable(lxgui main_fb.c posix.c statusbar.c navbar.c app.c)

target_compile_options(lxgui PRIVATE -Ofast)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -mstrict-align")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -mstrict-align")
set_target_properties(lxgui PROPERTIES LINK_FLAGS "-Ofast -s")
# include_directories(${CMAKE_SYSROOT}/usr/include/libdrm)
# link_directories(/home/daniil/lfsrv/riscv32-linux-musl-cross/riscv32-linux-musl/usr/lib)



# 3. Link LVGL and POSIX threads library
# LVGL automatically includes target libraries when added via add_subdirectory
target_link_libraries(lxgui PRIVATE lvgl pthread)

# 4. Enable the Linux Framebuffer driver via preprocessor definitions
target_compile_definitions(lxgui PRIVATE 
    LV_USE_LINUX_FBDEV=1
    LV_USE_POSIX=1
)

