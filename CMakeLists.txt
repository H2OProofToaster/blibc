cmake_minimum_required(VERSION 3.28.3)
project(blibc VERSION 0.1.0 LANGUAGES C)

# don't do this when building from workspace root
if(PROJECT_IS_TOP_LEVEL)
    enable_testing()
endif()

add_library(bencth_options INTERFACE)
target_compile_features(bencth_options INTERFACE c_std_11)
target_compile_options(bencth_options INTERFACE
  -Wall
  -Wextra
  -ffreestanding
  -nostdinc
  -fno-stack-protector
  -fno-tree-loop-distribute-patterns
)
target_link_options(bencth_options INTERFACE
  -nostdlib
  -static
)

add_subdirectory(libc) # libbencth links c::c
add_subdirectory(libbencth)

install(TARGETS bencth_c ARCHIVE DESTINATION lib) # libc.a
install(DIRECTORY libc/include/ DESTINATION include)
install(FILES $<TARGET_OBJECTS:bencth_start> DESTINATION lib RENAME b_crt.o) # runtime