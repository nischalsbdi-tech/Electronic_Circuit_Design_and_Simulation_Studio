CXX ?= g++
PKG_CONFIG ?= pkg-config

RAYLIB_CFLAGS := $(shell $(PKG_CONFIG) --cflags raylib 2>/dev/null)
RAYLIB_LIBS := $(shell $(PKG_CONFIG) --libs raylib 2>/dev/null)

# Fallback for Linux installations that provide Raylib but no pkg-config file.
ifeq ($(strip $(RAYLIB_LIBS)),)
RAYLIB_LIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
endif

CPPFLAGS += -Iinclude $(RAYLIB_CFLAGS)
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic
LDFLAGS ?=
LDLIBS += $(RAYLIB_LIBS)

TARGET := circuit_sim
SOURCES := src/main.cpp
HEADERS := $(wildcard include/*.hpp)
TEST_TARGET := tests/test_solver

.PHONY: all clean test

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(LDFLAGS) -o $@ $(SOURCES) $(LDLIBS)

$(TEST_TARGET): tests/test_solver.cpp include/Solver.hpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(LDFLAGS) -o $@ tests/test_solver.cpp

test: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET)
