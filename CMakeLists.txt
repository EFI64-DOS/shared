add_library(boot_headers INTERFACE)
target_include_directories(boot_headers INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/include" /usr/local/include /usr/local/include/efi)

add_library(serial OBJECT src/serial.c)
target_link_libraries(serial PUBLIC boot_headers)
target_compile_options(serial PRIVATE ${COMMON_CFLAGS})
