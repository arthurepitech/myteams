# Compiler and Compiler Flags
CC = gcc
CFLAGS = -I./include -W -Wall -Wextra -I../libs/myteams -luuid
LDFLAGS = -L../libs/myteams -lmyteams -Wl,-rpath,$(PWD)/../libs/myteams

# Directories
SRC_DIR = .
OBJ_DIR = obj

# Executable Name
EXEC_NAME = myteams_client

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
	$(CC) $(CFLAGS) $(LDFLAGS) -c $< -o $@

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
	@$(CC) $(CFLAGS) $(LDFLAGS) -MM -MT $(@:.d=.o) $< > $@
