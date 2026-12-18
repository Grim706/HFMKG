.PHONY: all configure build clean distclean rebuild debug release help

CMAKE ?= cmake
BUILD_DIR ?= build
BUILD_TYPE ?= Debug
GODOTCPP_TARGET ?= template_debug
GODOTCPP_API_VERSION ?= 4.3
GODOTCPP_DISABLE_EXCEPTIONS ?= OFF
TARGET ?= hfmkg
CMAKE_CXX_COMPILER ?=
CMAKE_GENERATOR_PLATFORM ?=

COMPILER ?= auto

ifeq ($(OS),Windows_NT)
HAS_CL := $(shell where cl.exe >nul 2>&1 && echo yes)
HAS_CLANG_CL := $(shell where clang-cl.exe >nul 2>&1 && echo yes)
HAS_CLANG := $(shell where clang++.exe >nul 2>&1 && echo yes)
HAS_GXX := $(shell where g++.exe >nul 2>&1 && echo yes)
HAS_NINJA := $(shell where ninja.exe >nul 2>&1 && echo yes)
HAS_NMAKE := $(shell where nmake.exe >nul 2>&1 && echo yes)

ifeq ($(COMPILER),auto)
ifneq ($(HAS_CL),)
COMPILER := msvc
else ifneq ($(HAS_CLANG_CL),)
COMPILER := clang
else ifneq ($(HAS_CLANG),)
COMPILER := clang
else ifneq ($(HAS_GXX),)
COMPILER := mingw
endif
endif

ifeq ($(COMPILER),msvc)
CMAKE_GENERATOR ?= $(if $(HAS_NINJA),Ninja,$(if $(HAS_NMAKE),NMake Makefiles,Visual Studio 17 2022))
ifeq ($(CMAKE_GENERATOR),Visual Studio 17 2022)
CMAKE_GENERATOR_PLATFORM ?= x64
endif
else ifeq ($(COMPILER),clang)
CMAKE_GENERATOR ?= $(if $(HAS_NINJA),Ninja,$(if $(HAS_NMAKE),NMake Makefiles,MinGW Makefiles))
ifeq ($(HAS_CLANG_CL),yes)
CMAKE_CXX_COMPILER ?= clang-cl
else
CMAKE_CXX_COMPILER ?= clang++
endif
else
CMAKE_GENERATOR ?= MinGW Makefiles
CMAKE_CXX_COMPILER ?= g++
endif
else
UNAME_S := $(shell uname -s 2>/dev/null)
ifeq ($(UNAME_S),Darwin)
CMAKE_GENERATOR ?= $(if $(shell command -v ninja 2>/dev/null),Ninja,Unix Makefiles)
else
CMAKE_GENERATOR ?= $(if $(shell command -v ninja 2>/dev/null),Ninja,Unix Makefiles)
endif
ifeq ($(COMPILER),clang)
CMAKE_CXX_COMPILER ?= clang++
else ifeq ($(COMPILER),gcc)
CMAKE_CXX_COMPILER ?= g++
endif
endif

CONFIGURE_ARGS := \
	-S . \
	-B "$(BUILD_DIR)" \
	-G "$(CMAKE_GENERATOR)" \
	"-DCMAKE_BUILD_TYPE=$(BUILD_TYPE)" \
	"-DGODOTCPP_TARGET=$(GODOTCPP_TARGET)" \
	"-DGODOTCPP_API_VERSION=$(GODOTCPP_API_VERSION)" \
	"-DGODOTCPP_DISABLE_EXCEPTIONS=$(GODOTCPP_DISABLE_EXCEPTIONS)"

ifneq ($(strip $(CMAKE_CXX_COMPILER)),)
CONFIGURE_ARGS += "-DCMAKE_CXX_COMPILER=$(CMAKE_CXX_COMPILER)"
endif

ifneq ($(strip $(CMAKE_GENERATOR_PLATFORM)),)
CONFIGURE_ARGS += "-A$(CMAKE_GENERATOR_PLATFORM)"
endif

all: build

configure:
	@"$(CMAKE)" $(CONFIGURE_ARGS)

build: configure
	@"$(CMAKE)" --build "$(BUILD_DIR)" --config $(BUILD_TYPE) --target $(TARGET) --parallel

debug:
	@"$(MAKE)" BUILD_TYPE=Debug GODOTCPP_TARGET=template_debug build

release:
	@"$(MAKE)" BUILD_TYPE=Release GODOTCPP_TARGET=template_release build

clean: distclean

distclean:
	@"$(CMAKE)" -E remove_directory "$(BUILD_DIR)"

rebuild: distclean build

help:
	@echo "HFMKG build targets:"
	@echo "  make              Configure and build the template_debug extension"
	@echo "  make debug        Build an explicit template_debug extension"
	@echo "  make release      Build a template_release extension"
	@echo "  make clean        Remove generated build files"
	@echo "  make rebuild      Reconfigure and rebuild from an empty build directory"
	@echo ""
	@echo "Useful variables:"
	@echo "  BUILD_DIR=<dir>                  Default: build"
	@echo "  CMAKE=<path-or-command>          Default: cmake"
	@echo "  CMAKE_GENERATOR=<generator>      Default: detected for Windows, macOS, or Linux"
	@echo "  COMPILER=<auto|msvc|mingw|clang|gcc>  Default: auto"
	@echo "  CMAKE_CXX_COMPILER=<compiler>    Optional explicit C++ compiler"
	@echo "  GODOTCPP_API_VERSION=<version>   Default: 4.3"
