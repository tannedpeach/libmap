###############################################################################
# Configuration
###############################################################################

CC       := clang
CFLAGS   := -g -Wall -Wextra -Werror -Iinclude
AR       := ar
ARFLAGS  := rcs

SRC_DIR  := src
INC_DIR  := include
TEST_DIR := tests
BUILD_DIR:= build
BIN_DIR  := bin

###############################################################################
# Sources and Targets
###############################################################################

# 1) All C source files for the library (libmap)
SRC_FILES  := $(wildcard $(SRC_DIR)/*.c)
OBJ_FILES  := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRC_FILES))

# 2) Static library name
LIB_NAME   := libmap.a
LIB_TARGET := $(BUILD_DIR)/$(LIB_NAME)

# 3) Test source files -> object files -> executables
TEST_FILES := $(wildcard $(TEST_DIR)/*.c)
TEST_OBJS  := $(patsubst $(TEST_DIR)/%.c,$(BUILD_DIR)/%.o,$(TEST_FILES))
TEST_BINS  := $(patsubst $(BUILD_DIR)/%.o,$(BIN_DIR)/%,$(TEST_OBJS))

###############################################################################
# Primary targets
###############################################################################

# 'all' will build the library and all test executables
all: $(LIB_TARGET) $(TEST_BINS)

# Build the static library from object files
$(LIB_TARGET): $(OBJ_FILES)
	@echo "  AR      $@"
	@mkdir -p $(BUILD_DIR)
	$(AR) $(ARFLAGS) $@ $^

# Build each test executable by linking the corresponding object and the library
$(BIN_DIR)/%: $(BUILD_DIR)/%.o $(LIB_TARGET)
	@echo "  LINK    $@"
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@

###############################################################################
# Pattern rules for building object files
###############################################################################

# Rule for building object files from src/
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@echo "  CC      $<"
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Rule for building object files from tests/
$(BUILD_DIR)/%.o: $(TEST_DIR)/%.c
	@echo "  CC      $<"
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

###############################################################################
# Housekeeping
###############################################################################

.PHONY: clean

clean:
	@echo "Cleaning up..."
	rm -rf $(BUILD_DIR) $(BIN_DIR)
