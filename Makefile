##
## EPITECH PROJECT, 2025
## minishell2
## File description:
## Makefile
##

BUILD = build

NAME = 42sh
SRC = $(addprefix src/, $(shell cat source_files/src.txt))
OBJ = $(addprefix $(BUILD)/, $(SRC:.c=.o))

TESTS = unit_tests
TEST_SRC = $(addprefix tests/, $(shell cat source_files/tests_src.txt))
TEST_SRC += $(filter-out src/main.c, $(SRC))
TEST_OBJ = $(addprefix $(BUILD)/, $(TEST_SRC:.c=.o))

MY_LIB_DIR = lib/my
MY_LIB_BUILD_DIR = $(BUILD)/$(MY_LIB_DIR)
MY_LIB = $(MY_LIB_BUILD_DIR)/libmy.a
MY_LIB_SRC = $(addprefix $(MY_LIB_DIR)/, $(shell cat source_files/lib_src.txt))
MY_LIB_OBJ = $(addprefix $(BUILD)/, $(MY_LIB_SRC:.c=.o))

CC = gcc
C_VERSION_FLAG = -std=gnu2x
INCLUDE_DIRS = -Iinclude
WARNING_FLAGS = -Wall -Wextra -Wshadow
CFLAGS = $(C_VERSION_FLAG) $(INCLUDE_DIRS) $(WARNING_FLAGS)
LDFLAGS = -L$(MY_LIB_BUILD_DIR) -lmy

ifdef DEBUG
CFLAGS += -g3
endif

ifdef COVERAGE
BUILD = build/gcov
CFLAGS += --coverage
LDFLAGS += -lgcov
endif

C_CYAN= "\033[0;36m"
C_GREEN = "\033[0;32m"
C_RED = "\033[0;31m"
C_END = "\033[0m"

ifdef VERBOSE
	QUIET = @
else
	QUIET =
endif

define write_log
	$(if $(VERBOSE), @echo -e $(2) $(1) $(C_END),)
endef

.PHONY: all re clean fclean tests_run

all: $(BUILD) $(NAME) $(TESTS)

$(BUILD):
	@$(call write_log, "Creating build directory", $(C_CYAN))
	$(QUIET)mkdir -p $@

$(BUILD)/%.o: %.c
	@$(call write_log, "Compiling $<", $(C_CYAN))
	$(QUIET)mkdir -p $(dir $@)
	$(QUIET)$(CC) $(CFLAGS) -c -o $@ $<

$(MY_LIB): $(MY_LIB_OBJ)
	@$(call write_log, "Linking lib files into $@", $(C_GREEN))
	$(QUIET)ar rc $@ $(MY_LIB_OBJ)

$(NAME): $(MY_LIB) $(OBJ)
	@$(call write_log, "Linking source files into $@", $(C_GREEN))
	$(QUIET)$(CC) -o $@ $(OBJ) $(LDFLAGS)

$(TESTS): $(MY_LIB) $(TEST_OBJ)
	@$(call write_log, "Linking tests files into $@", $(C_GREEN))
	$(QUIET)$(CC) -o $@ $(TEST_OBJ) $(LDFLAGS) -lcriterion

tests_run:
	$(QUIET)$(MAKE) COVERAGE=1 $(TESTS)
	@$(call write_log, "Running tests", $(C_GREEN))
	$(QUIET)./$(TESTS)
	$(QUIET)gcovr --exclude tests/

clean:
	@$(call write_log, "Removing build directory", $(C_RED))
	$(QUIET)rm -rf $(BUILD)/

fclean: clean
	@$(call write_log, "Removing binaries and libs", $(C_RED))
	$(QUIET)rm -f $(NAME)
	$(QUIET)rm -f $(TESTS)

re: fclean all
