all: dev

CC := clang++
CFLAGS := -std=c++11 -Wall
BUILDFLAGS := -O2 -flto=thin
DEVFLAGS := -g
LIBFLAGS := -I..

SRC := $(wildcard ../lib/*.cpp) main.cpp
TARGET := visualizer

# Makefile nonsense
UNAME_S := $(shell uname -s)
UNAME_M := $(shell uname -m)
ifeq ($(UNAME_S),Darwin)
  PLATFORM := MACOS
else ifeq ($(UNAME_S),Linux)
  ifeq ($(UNAME_M),x86_64)
    PLATFORM := LINUX_AMD64
  else ifneq ($(filter aarch64 arm64,$(UNAME_M)),)
    PLATFORM := LINUX_ARM64
  else ifneq ($(filter i%86,$(UNAME_M)),)
    PLATFORM := LINUX_I386
  endif
endif

# Raylib realted flags
RAYFLAGS_MACOS       := -I../deps/raylib-6.2_macos/include \
												../deps/raylib-6.2_macos/lib/libraylib.a \
												-framework CoreVideo -framework IOKit -framework Cocoa -framework GLUT -framework OpenGL -framework QuartzCore
RAYFLAGS_LINUX_AMD64 := -I../deps/raylib-6.2_linux_amd64/include \
												../deps/raylib-6.2_linux_amd64/lib/libraylib.a \
												-lGL -lm -lpthread -ldl -lrt -lX11
RAYFLAGS_LINUX_ARM64 := -I../deps/raylib-6.2_linux_arm64/include \
												../deps/raylib-6.2_linux_arm64/lib/libraylib.a \
												-lGL -lm -lpthread -ldl -lrt -lX11
RAYFLAGS_LINUX_I386  := -I../deps/raylib-6.2_linux_i386/include \
												../deps/raylib-6.2_linux_i386/lib/libraylib.a \
												-lGL -lm -lpthread -ldl -lrt -lX11
RAYFLAGS := $(RAYFLAGS_$(PLATFORM))

build:
	$(CC) $(CFLAGS) $(LIBFLAGS) $(BUILDFLAGS) $(SRC) $(LDFLAGS) -o $(TARGET) $(RAYFLAGS)

dev:
	$(CC) $(CFLAGS) $(LIBFLAGS) $(DEVFLAGS) $(SRC) $(LDFLAGS) -o $(TARGET) $(RAYFLAGS)
