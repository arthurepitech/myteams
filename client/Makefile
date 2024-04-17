# Compiler and Compiler Flags
CC = gcc
CFLAGS = -Wall -g -I./include

# Directories
SRC_DIR = .
OBJ_DIR = obj

# Executable Name
EXEC_NAME = main

# Source and Object Files
SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# Default Target
all: $(EXEC_NAME)

# Linking
$(EXEC_NAME): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@

# Compiling
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Clean Up
clean:
	@rm -rf $(OBJ_DIR)
	@echo "Cleaned object files."

# Full Clean Up
fclean: clean
	rm -f $(EXEC_NAME)
	@echo "Cleaned all compiled files."

# Recompile
re: fclean all

# Include dependencies
-include $(OBJECTS:.o=.d)

# Generate dependencies
$(OBJ_DIR)/%.d: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	@$(CC) $(CFLAGS) -MM -MT $(@:.d=.o) $< > $@
