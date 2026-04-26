# Compiler and flags
CXX = g++
CC = gcc
CXXFLAGS = -std=c++2b -Wall -Wextra -O2 -pthread
CFLAGS = -Wall -Wextra -O2

# Directories
SRC_DIR = src
BIN_DIR = bin
OBJ_DIR = obj
TEST_DIR = tests

# Source files
SRCS = $(SRC_DIR)/main.cpp \
       $(SRC_DIR)/core/engine.cpp \
       $(SRC_DIR)/core/engine_run.cpp \
       $(SRC_DIR)/core/config.cpp \
       $(SRC_DIR)/layer2/ethernet.cpp \
       $(SRC_DIR)/layer2/arp.cpp \
       $(SRC_DIR)/layer3/ip.cpp \
       $(SRC_DIR)/layer3/icmp.cpp \
       $(SRC_DIR)/layer4/tcp.cpp \
       $(SRC_DIR)/layer4/udp.cpp \
       $(SRC_DIR)/utils/checksum.cpp \
       $(SRC_DIR)/utils/random.cpp \
       $(SRC_DIR)/utils/cli.cpp

# Object files
OBJS = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRCS))

# Target binary
TARGET = $(BIN_DIR)/hermes

# Default target
all: dirs $(TARGET)

# Create output directories
dirs:
	@mkdir -p $(BIN_DIR)
	@mkdir -p $(OBJ_DIR)/core
	@mkdir -p $(OBJ_DIR)/layer2
	@mkdir -p $(OBJ_DIR)/layer3
	@mkdir -p $(OBJ_DIR)/layer4
	@mkdir -p $(OBJ_DIR)/utils

# Link
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Compile C++ sources
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -I$(SRC_DIR) -c $< -o $@

# Clean
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

# Rebuild
rebuild: clean all

# Run (requires sudo for raw sockets)
run: all
	@echo "Run with: sudo $(TARGET) --help"

.PHONY: all dirs clean rebuild run
