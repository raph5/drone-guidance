all: dev

CC := clang++
CFLAGS := -std=c++11 -Wall -Wextra
BUILDFLAGS := -O2 -flto=thin
DEVFLAGS := -g
LIBFLAGS := -I..

SRC := $(wildcard ../lib/*.cpp) main.cpp
TARGET := quadratic-simulation

build:
	$(CC) $(CFLAGS) $(LIBFLAGS) $(BUILDFLAGS) $(SRC) -o $(TARGET)

dev:
	$(CC) $(CFLAGS) $(LIBFLAGS) $(DEVFLAGS) $(SRC) -o $(TARGET)
