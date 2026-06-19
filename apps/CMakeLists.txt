cmake_minimum_required(VERSION 3.15)
project(lxgui_apps C)

set(CMAKE_C_STANDARD 99)

# Общие флаги компиляции для всех таргетов
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -mstrict-align")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -mstrict-align")

# Пути к LVGL и конфигурации lxgui
set(LVGL_DIR "/home/daniil/lfsrv/lxgui/lvgl")
if(NOT DEFINED LV_BUILD_CONF_DIR)
    set(LV_BUILD_CONF_DIR "/home/daniil/lfsrv/lxgui")
endif()

# Делаем переменную глобальной для дочерних папок
set(LV_BUILD_CONF_DIR ${LV_BUILD_CONF_DIR} CACHE PATH "Path to config")

# Подключаем LVGL (создает библиотеку 'lvgl')
add_subdirectory(${LVGL_DIR} ${CMAKE_CURRENT_BINARY_DIR}/lvgl_build)

# --- Создаем общую библиотеку из корневых файлов ---
add_library(lx_core STATIC 
    ../app.c
    ../statusbar.c 
    ../navbar.c 
    ../posix.c
    appentry.c
)

# Задаем настройки для этой общей библиотеки
target_include_directories(lx_core PUBLIC ${LV_BUILD_CONF_DIR})
target_compile_options(lx_core PRIVATE -Ofast)
target_compile_definitions(lx_core PRIVATE 
    LV_USE_LINUX_FBDEV=1
    LV_USE_POSIX=1
)
target_link_libraries(lx_core PUBLIC lvgl pthread)


# --- Автоматический поиск и подключение приложений ---
file(GLOB APP_DIRS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/*)

# --- Явное подключение ваших приложений ---
add_subdirectory(helloexample)
add_subdirectory(calculator)