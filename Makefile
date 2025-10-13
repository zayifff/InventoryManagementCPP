# ===== Inventory Management System Makefile =====

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -g -Iinclude -Iexternal/include

# Directories
SRC_DIR = src
OBJ_DIR = build

# Source and object files
SRC = $(wildcard $(SRC_DIR)/*.cpp)
OBJ = $(SRC:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

# Output executable
TARGET = main.exe

# Default target
all: $(TARGET)

# Link all object files
$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $@
	@echo "Build successful: $(TARGET)"

# Compile .cpp → .o into build/
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Ensure build/ directory exists
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Clean build files
clean:
	@rm -rf $(OBJ_DIR) $(TARGET)
	@echo "Cleaned build files"

# Rebuild: clean + all
rebuild: clean all

.PHONY: all clean rebuild
