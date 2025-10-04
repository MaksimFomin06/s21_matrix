CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
GCOV_FLAGS = -fprofile-arcs -ftest-coverage
LIBS = -lcheck -lm -lsubunit -lpthread

BUILD_DIR = build
GCOV_DIR = gcov_report

LIB_NAME = s21_matrix.a
TEST_EXEC = test

SRCS = s21_base_matrix.c s21_arithmetic_matrix.c s21_help_func.c s21_other_matrix.c
OBJS = $(SRCS:%.c=$(BUILD_DIR)/%.o)
TEST_SRCS = test_matrix.c

.PHONY: all clean test s21_matrix.a gcov_report rebuild valgrind

all: s21_matrix.a

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

s21_matrix.a: $(OBJS)
	ar rcs $(LIB_NAME) $(OBJS)
	ranlib $(LIB_NAME)
	@echo "Library $(LIB_NAME) built successfully"

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

test: $(LIB_NAME)
	$(CC) $(CFLAGS) $(TEST_SRCS) -L. -l:$(LIB_NAME) -o $(TEST_EXEC) $(LIBS)
	@echo "Running tests..."
	@./$(TEST_EXEC) || (echo "Tests failed"; exit 1)

valgrind: $(LIB_NAME)
	$(CC) $(CFLAGS) $(TEST_SRCS) -L. -l:$(LIB_NAME) -o $(TEST_EXEC) $(LIBS)
	@echo "Running valgrind..."
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --verbose --log-file=valgrind-out.txt ./$(TEST_EXEC)

gcov_report: clean
	@echo "Generating coverage report..."
	$(CC) $(CFLAGS) $(GCOV_FLAGS) $(SRCS) $(TEST_SRCS) -o $(TEST_EXEC) $(LIBS)
	@./$(TEST_EXEC) > /dev/null 2>&1
	@mkdir -p $(GCOV_DIR)
	@lcov --capture --directory . --output-file $(GCOV_DIR)/coverage.info
	@lcov --remove $(GCOV_DIR)/coverage.info "test_*.c" -o $(GCOV_DIR)/filtered.info --ignore-errors unused
	@genhtml $(GCOV_DIR)/filtered.info --output-directory $(GCOV_DIR)
	@echo "Coverage report generated: $(GCOV_DIR)/index.html"
	@echo "Coverage summary:"
	@lcov --summary $(GCOV_DIR)/filtered.info 2>/dev/null | grep -E "lines|functions" || true
	@xdg-open $(GCOV_DIR)/index.html 2>/dev/null || open $(GCOV_DIR)/index.html 2>/dev/null || echo "Open $(GCOV_DIR)/index.html in your browser"

clean:
	@echo "Cleaning..."
	rm -rf $(BUILD_DIR) $(GCOV_DIR)
	rm -f $(LIB_NAME) $(TEST_EXEC) *.gcno *.gcda *.info valgrind-out.txt
	@echo "Clean completed"

rebuild: clean all