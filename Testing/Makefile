# Makefile for C++ tests with proper coverage reporting

# Компилятор и флаги
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -g
COVERAGE_FLAGS = -fprofile-arcs -ftest-coverage
LDFLAGS = -lgcov -lboost_unit_test_framework

# Пути
SRC_DIR = ../Containers
TEST_DIR = .
BUILD_DIR = build
REPORT_DIR = coverage_report
BIN_DIR = bin

# Утилиты для отчётов
GCOV = gcov
LCOV = lcov
GENHTML = genhtml

# Найти все существующие исходные файлы
EXISTING_SOURCES := $(wildcard $(SRC_DIR)/*.cpp)
EXISTING_HEADERS := $(wildcard $(SRC_DIR)/*.h $(SRC_DIR)/*.hpp)

# Тестовые файлы
TEST_SOURCES := $(wildcard $(TEST_DIR)/test_*.cpp)
TEST_EXECUTABLES := $(TEST_SOURCES:$(TEST_DIR)/%.cpp=$(BIN_DIR)/%)

.PHONY: all tests coverage clean clean-all help run-all-tests debug

# Основная цель
all: tests

# Сборка всех тестов
tests: $(TEST_EXECUTABLES)

# Запуск всех тестов
run-all-tests: tests
	@echo "Running all tests..."
	@for test in $(TEST_EXECUTABLES); do \
		if [ -f $$test ]; then \
			echo "Running $$test..."; \
			$$test || exit 1; \
		else \
			echo "Warning: $$test not found"; \
		fi \
	done
	@echo "All tests completed successfully!"

# Правило для сборки отдельных тестов
$(BIN_DIR)/test_%: $(TEST_DIR)/test_%.cpp $(EXISTING_SOURCES)
	@echo "Building $@ from $<"
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(COVERAGE_FLAGS) -I$(SRC_DIR) -o $@ $< $(EXISTING_SOURCES) $(LDFLAGS)

# Генерация отчёта о покрытии (ищем gcda файлы в bin/)
coverage: run-all-tests
	@echo "Generating coverage reports..."
	@mkdir -p $(REPORT_DIR)
	
	@echo "Looking for gcda files..."
	@find $(BIN_DIR) -name "*.gcda" | while read file; do \
		echo "Found: $$file"; \
	done
	
	# Сбор данных покрытия из bin/
	@-$(LCOV) --capture --directory $(BIN_DIR) --output-file $(BUILD_DIR)/coverage.info --ignore-errors mismatch 2>/dev/null
	
	# Удаление системных файлов из отчёта
	@-$(LCOV) --remove $(BUILD_DIR)/coverage.info '/usr/*' '*/test/*' --output-file $(BUILD_DIR)/coverage_filtered.info 2>/dev/null
	
	# Генерация HTML отчёта
	@if [ -f $(BUILD_DIR)/coverage_filtered.info ]; then \
		$(GENHTML) $(BUILD_DIR)/coverage_filtered.info --output-directory $(REPORT_DIR) --quiet; \
		echo "Coverage report generated in $(REPORT_DIR)/index.html"; \
		echo "Files covered:"; \
		$(LCOV) --list $(BUILD_DIR)/coverage_filtered.info 2>/dev/null | grep -E "^SF:" | sed 's/^SF: //' | while read file; do \
			echo "  - $$file"; \
		done || true; \
	else \
		echo "Warning: No coverage data found"; \
		echo "Check if .gcda files exist:"; \
		find . -name "*.gcda" 2>/dev/null | while read file; do \
			echo "  $$file"; \
		done || echo "  No gcda files found"; \
	fi

# Альтернативный метод - используем gcov напрямую
coverage-direct: run-all-tests
	@echo "Generating direct coverage report..."
	@mkdir -p $(REPORT_DIR)
	
	@echo "=== Direct GCOV Coverage Report ===" > $(REPORT_DIR)/direct_coverage.txt
	@for src_file in $(EXISTING_SOURCES); do \
		if [ -f $$src_file ]; then \
			base_name=$$(basename $$src_file); \
			echo "Processing $$base_name..."; \
			echo "$$base_name:" >> $(REPORT_DIR)/direct_coverage.txt; \
			cd $(BIN_DIR) && $(GCOV) ../$$src_file 2>/dev/null | grep -E "Lines|File" >> ../$(REPORT_DIR)/direct_coverage.txt 2>/dev/null || echo "  No coverage data" >> ../$(REPORT_DIR)/direct_coverage.txt; \
			echo "" >> ../$(REPORT_DIR)/direct_coverage.txt; \
		fi \
	done
	@echo "Direct coverage report: $(REPORT_DIR)/direct_coverage.txt"
	@cat $(REPORT_DIR)/direct_coverage.txt

# Проверка покрытия файлов
check-coverage-files:
	@echo "=== Coverage File Check ==="
	@echo "GCDA files:"
	@find . -name "*.gcda" -type f 2>/dev/null | while read file; do \
		echo "  $$file"; \
	done || echo "  No gcda files found"
	@echo ""
	@echo "GCNO files:"
	@find . -name "*.gcno" -type f 2>/dev/null | while read file; do \
		echo "  $$file"; \
	done || echo "  No gcno files found"

# Запуск конкретного теста
test-%: $(BIN_DIR)/test_%
	@echo "Running $<..."
	./$<

# Очистка
clean:
	rm -rf $(BUILD_DIR)
	rm -rf $(REPORT_DIR)
	rm -rf $(BIN_DIR)
	find . -name "*.gcda" -delete 2>/dev/null || true
	find . -name "*.gcno" -delete 2>/dev/null || true
	find . -name "*.gcov" -delete 2>/dev/null || true

# Отладка
debug:
	@echo "=== DEBUG INFORMATION ==="
	@echo "SRC_DIR: $(SRC_DIR)"
	@echo "EXISTING_SOURCES: $(EXISTING_SOURCES)"
	@echo "EXISTING_HEADERS: $(EXISTING_HEADERS)"
	@echo "TEST_SOURCES: $(TEST_SOURCES)"
	@echo "TEST_EXECUTABLES: $(TEST_EXECUTABLES)"
	@echo "=== Coverage files ==="
	@find . -name "*.gcda" -o -name "*.gcno" 2>/dev/null | sort || echo "No coverage files found"
	@echo "=== END DEBUG ==="

# Справка
help:
	@echo "Available targets:"
	@echo "  all                  - Build all tests"
	@echo "  tests                - Build all tests"
	@echo "  run-all-tests        - Build and run all tests"
	@echo "  coverage             - Generate HTML coverage report"
	@echo "  coverage-direct      - Generate direct text coverage report"
	@echo "  check-coverage-files - Check coverage files"
	@echo "  test-<name>          - Run specific test"
	@echo "  debug                - Show debug information"
	@echo "  clean                - Clean build files"
	@echo ""
	@echo "Available tests:"
	@for test in $(TEST_SOURCES); do \
		base=$$(basename $$test .cpp); \
		echo "  $$base"; \
	done