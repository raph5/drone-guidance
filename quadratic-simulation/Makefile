all: dev

CC := clang++
CFLAGS := -std=c++11 -Wall -Wextra
BUILDFLAGS := -O2 -flto=thin
DEVFLAGS := -g
LIBFLAGS := -I..

# Ajout des bibliothèques nécessaires pour Raylib (Linux)
LDFLAGS := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

SRC := $(wildcard ../lib/*.cpp) main.cpp
TARGET := quadratic-simulation

build:
	$(CC) $(CFLAGS) $(LIBFLAGS) $(BUILDFLAGS) $(SRC) $(LDFLAGS) -o $(TARGET)

dev:
	$(CC) $(CFLAGS) $(LIBFLAGS) $(DEVFLAGS) $(SRC) $(LDFLAGS) -o $(TARGET)
