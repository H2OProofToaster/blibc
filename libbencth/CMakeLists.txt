enable_language(ASM)

add_library(bencth STATIC
    src/allocator.c
    src/exit.c
    src/file.c
    src/memory.c
    src/print.c
    src/b_string.c
)

add_library(bencth::bencth ALIAS bencth)

target_include_directories(bencth PUBLIC include)

target_link_libraries(bencth PRIVATE bencth_options)
target_link_libraries(bencth PUBLIC c::c)
