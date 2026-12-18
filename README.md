# godot-cpp template
This repository serves as a quickstart template for GDExtension development with Godot 4.0+.

## Contents
* Preconfigured source files for C++ development of the GDExtension ([src/](./src/))
* An empty Godot project in [project/](./project), to test the GDExtension
* godot-cpp as a submodule (`godot-cpp/`)
* GitHub Issues template ([.github/ISSUE_TEMPLATE.yml](./.github/ISSUE_TEMPLATE.yml))
* GitHub CI/CD workflows to publish your library packages when creating a release ([.github/workflows/builds.yml](./.github/workflows/builds.yml))
* An SConstruct file with various functions, such as boilerplate for [Adding documentation](https://docs.godotengine.org/en/stable/tutorials/scripting/cpp/gdextension_docs_system.html)

## Usage - Template

To use this template, log in to GitHub and click the green "Use this template" button at the top of the repository page. This will let you create a copy of this repository with a clean git history.

To get started with your new GDExtension, do the following:

* clone your repository to your local computer
* initialize the godot-cpp git submodule via `git submodule update --init`
* change the name of the compiled library file inside the [SConstruct](./SConstruct) file by modifying the `libname` string.
  * change the paths of the to be loaded library name inside the [project/bin/example.gdextension](./project/bin/example.gdextension) file, by replacing `EXTENSION-NAME` with the name you chose for `libname`.
* change the `entry_symbol` string inside [project/bin/example.gdextension](./project/bin/example.gdextension) file.
  * rename the `example_library_init` function in [src/register_types.cpp](./src/register_types.cpp) to the same name you chose for `entry_symbol`.
* change the name of the `project/bin/example.gdextension` file

Now, you can build the project with the following command:

```shell
scons
```

If the build command worked, you can test it with the [project](./project) project. Import it into Godot, open it, and launch the main scene. You should see it print the following line in the console:

```
Type: 24
```

### Configuring an IDE
You can develop your own extension with any text editor and by invoking scons on the command line, but if you want to work with an IDE (Integrated Development Environment), you can use a compilation database file called `compile_commands.json`. Most IDEs should automatically identify this file, and self-configure appropriately.
To generate the database file, you can run one of the following commands in the project root directory:
```shell
# Generate compile_commands.json while compiling
scons compiledb=yes

# Generate compile_commands.json without compiling
scons compiledb=yes compile_commands.json
```

## Build with CMake

The root `CMakeLists.txt` builds the HFMKG GDExtension and copies the resulting library to `project/bin/<platform>`.
In VS Code, select a CMake kit matching your compiler (for example, MinGW for the existing Windows toolchain), configure the project, and build the `hfmkg` target.

The build targets Godot API 4.3 by default and keeps exception handling enabled to match the existing SCons configuration. These can be changed through the `GODOTCPP_API_VERSION` and `GODOTCPP_DISABLE_EXCEPTIONS` CMake cache options.

## Build with make

From the repository root, the `Makefile` provides the same CMake build through GNU Make on Windows, Linux, and macOS:

```shell
make
```

Requirements:

- CMake 3.17 or newer
- Python 3.4 or newer
- Git
- A C++17 compiler
- GNU Make

On Windows, use a terminal with MinGW-w64 and GNU Make available on `PATH`. On Linux and macOS, Make, CMake, Python, Git, and the system C++ compiler must be available on `PATH`.

Available targets:

```shell
make              # configure and build the debug extension
make debug        # explicitly build template_debug
make release      # build template_release
make clean        # remove build outputs
make rebuild      # rebuild from an empty build directory
make help         # show common build variables
```

The build directory, CMake executable, and API version can be overridden, for example:

```shell
make BUILD_DIR=build-release BUILD_TYPE=Release GODOTCPP_TARGET=template_release
```

### Compiler support

The Makefile is a portable CMake wrapper; CMake selects the compiler-specific build flags. It does not compile source files directly.

| Environment | Typical setup |
| --- | --- |
| MinGW-w64/MSYS2 | Add `g++`, `cmake`, and `mingw32-make` or `make` to `PATH`. The Makefile detects MinGW automatically. |
| LLVM/Clang | Run `make COMPILER=clang CMAKE_CXX_COMPILER=clang++` on Linux/macOS or `make COMPILER=clang CMAKE_CXX_COMPILER=clang++` in a Windows shell. |
| MSVC | Open an x64 Native Tools or Visual Studio Developer Command Prompt, so `cl.exe` is available, then run `make`. |
| Ninja | Install Ninja and it will be used automatically when available. |

The compiler and CMake generator can always be selected explicitly:

```shell
make COMPILER=mingw CMAKE_GENERATOR="Ninja"
make COMPILER=clang CMAKE_CXX_COMPILER=clang++ CMAKE_GENERATOR="Ninja"
make COMPILER=msvc CMAKE_GENERATOR="Visual Studio 17 2022" CMAKE_GENERATOR_PLATFORM=x64
```

For MSVC, the current environment must include Visual Studio build tools and its `cl.exe`, `link.exe`, and Windows SDK variables. This is normally guaranteed by an x64 Native Tools/Developer Command Prompt.

## Usage - Actions

This repository comes with continuous integration (CI) through a GitHub action that tests building the GDExtension.
It triggers automatically for each pushed change. You can find and edit it in [builds.yml](.github/workflows/ci.yml).

There is also a workflow ([make_build.yml](.github/workflows/make_build.yml)) that builds the GDExtension for all supported platforms that you can use to create releases.
You can trigger this workflow manually from the `Actions` tab on GitHub.
After it is complete, you can find the file `godot-cpp-template.zip` in the `Artifacts` section of the workflow run.
