# csci-221-raytracer

## setup instructions

### 0. a C++ compiler
we support `clang` or `gcc`. msvc might also work but nobody here has Windows computers so we don't care

- macOS: open Terminal, type `clang`, press enter
  - if it says `clang: error: no input files` then you've got it installed
  - if there's a popup asking you to install things, go do that
- Linux: get it from your package manager
  - you might also need `libstdc++` or something like that

### 1. CMake
this project builds using CMake which is just better than Makefiles imo

you can install CMake:
- from the [official website](https://cmake.org/download/#latest); use the links under **Binary Distributions**
- on Linux, from your Package Manager, where it is probably called `cmake`
- on macOS, from Homebrew: https://formulae.brew.sh/formula/cmake

### 2. setting up the CMake project

Open a terminal to the project directory.
```sh
mkdir build   # where the build files are going to go
cd build

cmake ..
```

### 3. building the application

run `cmake --build .` from inside your new `build` directory.

### 4. running the application

run `main` or `default_scene` in the `build` directory.
(ex. `./main`, `./default_scene`)
