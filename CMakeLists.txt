add_library(boot_headers INTERFACE)
target_include_directories(boot_headers INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/include" /usr/local/include /usr/local/include/efi)
