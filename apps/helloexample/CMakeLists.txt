# Автоматически берем имя текущей папки приложения как название бинарника (например: helloexample)
get_filename_component(APP_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)

# Ищем исходные файлы .c и .h только внутри этой папки приложения
file(GLOB APP_SOURCES "*.c" "*.h")

# Создаем исполняемый файл
add_executable(${APP_NAME} ${APP_SOURCES})

# --- ОРГАНИЗАЦИЯ СТРУКТУРЫ В ДИРЕКТОРИИ BUILD ---
# Задаем путь: build/apps/имя_приложения/
set(APP_OUTPUT_DIR "${CMAKE_BINARY_DIR}/applications/${APP_NAME}")

# Указываем компилятору собирать бинарник именно в эту индивидуальную папку
set_target_properties(${APP_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${APP_OUTPUT_DIR}"
)

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/app.conf"
    "${APP_OUTPUT_DIR}/app.conf"
    COPYONLY
)

# Индивидуальные флаги оптимизации и линковки
target_compile_options(${APP_NAME} PRIVATE -Ofast)
set_target_properties(${APP_NAME} PROPERTIES LINK_FLAGS "-Ofast -s")

# Линкуем приложение с lx_core
target_link_libraries(${APP_NAME} PRIVATE lx_core)
