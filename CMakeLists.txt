cmake_minimum_required(VERSION 3.28.3)
project(blibc VERSION 89.1.0 LANGUAGES C ASM)

enable_testing()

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

add_subdirectory(libc)
add_subdirectory(libbencth)
