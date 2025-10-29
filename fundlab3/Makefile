CC=gcc
CFLAGS= -Wall -Werror -Wextra
CLIBS= -lm

SOURCES=lab3.a
TEST_TEMPLATES_DIR=./test_templates
EXECUTABLES=$(SOURCES:.c=.a)
BASH=bash

SUCCESS_CMD=$(BASH) $(TEST_TEMPLATES_DIR)/success_cmd
FAILED_CMD=$(BASH) $(TEST_TEMPLATES_DIR)/failed_cmd
SUCCESS_OFILE=$(BASH) $(TEST_TEMPLATES_DIR)/success_ofile
FAILED_OFILE=$(BASH) $(TEST_TEMPLATES_DIR)/failed_ofile

.PHONY: all test clean

all: $(EXECUTABLES)

lab3.a: lab3.c lab3_func.c lab3.h
	$(CC) $(CFLAGS) lab3.c lab3_func.c $(CLIBS) -o lab3.a

clean:
	rm -r -f *.a


test: test_multiple test_triangle test_invalid_args test_conversion_error test_special_cases test_boundary

test_quadratic:
	@echo "SKIPPING: Quadratic tests require output file comparison"
	@echo "Use: make test_quadratic_files for file-based tests"

test_quadratic_files:
	@$(SUCCESS_OFILE) "./lab3.a -q 0.0001 1 -3 2" "expected_quadratic_2roots.txt"
	@echo "TEST: Quadratic equation with two roots passed"
	@$(SUCCESS_OFILE) "./lab3.a -q 0.0001 1 2 1" "expected_quadratic_1root.txt"
	@echo "TEST: Quadratic equation with one root passed"
	@$(SUCCESS_OFILE) "./lab3.a -q 0.0001 1 1 1" "expected_quadratic_no_roots.txt"
	@echo "TEST: Quadratic equation with no real roots passed"

test_multiple:
	@$(SUCCESS_CMD) "./lab3.a -m 10 5" "Кратно."
	@echo "TEST: Multiple numbers passed"
	@$(SUCCESS_CMD) "./lab3.a -m 10 3" "Некратно."
	@echo "TEST: Non-multiple numbers passed"
	@$(SUCCESS_CMD) "./lab3.a -m -15 5" "Кратно."
	@echo "TEST: Negative multiple numbers passed"
	@$(SUCCESS_CMD) "./lab3.a -m 15 -5" "Кратно."
	@echo "TEST: Negative divisor passed"
	@$(FAILED_CMD) "./lab3.a -m 10 0" 1 "Нужно ввести два ненулевых целых числа."
	@echo "TEST: Zero divisor for -m passed"
	@$(FAILED_CMD) "./lab3.a -m 0 5" 1 "Нужно ввести два ненулевых целых числа."
	@echo "TEST: Zero dividend for -m passed"
	@$(FAILED_CMD) "./lab3.a -m 10" 1 "Неправильное количество аргументов."
	@echo "TEST: Invalid argument count for -m passed"

test_triangle:
	@$(SUCCESS_CMD) "./lab3.a -t 0.0001 3 4 5" "Могут являться длинами сторон прямоугольного треугольника."
	@echo "TEST: Pythagorean triangle (3,4,5) passed"
	@$(SUCCESS_CMD) "./lab3.a -t 0.0001 5 12 13" "Могут являться длинами сторон прямоугольного треугольника."
	@echo "TEST: Pythagorean triangle (5,12,13) passed"
	@$(SUCCESS_CMD) "./lab3.a -t 0.0001 6 8 10" "Могут являться длинами сторон прямоугольного треугольника."
	@echo "TEST: Pythagorean triangle (6,8,10) passed"
	@$(SUCCESS_CMD) "./lab3.a -t 0.0001 1 1 1" "Не могут являться длинами сторон прямоугольного треугольника."
	@echo "TEST: Non-Pythagorean triangle passed"
	@$(SUCCESS_CMD) "./lab3.a -t 0.0001 3 5 7" "Не могут являться длинами сторон прямоугольного треугольника."
	@echo "TEST: Non-Pythagorean triangle (3,5,7) passed"
	@$(FAILED_CMD) "./lab3.a -t 0.0001 0 4 5" 1 "Не могут являться длинами сторон треугольника."
	@echo "TEST: Zero side length passed"
	@$(FAILED_CMD) "./lab3.a -t 0.0001 -3 4 5" 1 "Не могут являться длинами сторон треугольника."
	@echo "TEST: Negative side length passed"
	@$(FAILED_CMD) "./lab3.a -t 0 3 4 5" 1 "Неправильное значение epsilon."
	@echo "TEST: Invalid epsilon for -t passed"
	@$(FAILED_CMD) "./lab3.a -t 0.0001 3 4" 1 "Неправильное количество аргументов."
	@echo "TEST: Invalid argument count for -t passed"

test_invalid_args:
	@$(FAILED_CMD) "./lab3.a" 1 "Неправильный ввод."
	@echo "TEST: No arguments passed"
	@$(FAILED_CMD) "./lab3.a -x 1 2 3" 1 "Неправильный ввод."
	@echo "TEST: Invalid flag passed"
	@$(FAILED_CMD) "./lab3.a -q" 1 "Неправильное количество аргументов."
	@echo "TEST: Insufficient arguments for -q passed"
	@$(FAILED_CMD) "./lab3.a -m" 1 "Неправильное количество аргументов."
	@echo "TEST: Insufficient arguments for -m passed"
	@$(FAILED_CMD) "./lab3.a -t" 1 "Неправильное количество аргументов."
	@echo "TEST: Insufficient arguments for -t passed"

test_conversion_error:
	@$(FAILED_CMD) "./lab3.a -q abc 1 2 3" 3 "Ошибка перевода строки в число."
	@echo "TEST: String to number conversion error for epsilon passed"
	@$(FAILED_CMD) "./lab3.a -q 0.0001 abc 2 3" 3 "Ошибка перевода строки в число."
	@echo "TEST: String to number conversion error for coefficient a passed"
	@$(FAILED_CMD) "./lab3.a -m abc 5" 3 "Ошибка перевода строки в число."
	@echo "TEST: String to number conversion error for -m passed"
	@$(FAILED_CMD) "./lab3.a -m 10 def" 3 "Ошибка перевода строки в число."
	@echo "TEST: String to number conversion error for second argument -m passed"

test_special_cases:
	@$(SUCCESS_OFILE) "./lab3.a -q 0.0001 0 0 5" "expected_no_solution.txt"
	@echo "TEST: No solution for 0x + 0y + 5 = 0 passed"
	@$(SUCCESS_OFILE) "./lab3.a -q 0.0001 0 0 0" "expected_infinite_solutions.txt"
	@echo "TEST: Infinite solutions passed"

test_boundary:
	@$(SUCCESS_CMD) "./lab3.a -m 1 1" "Кратно."
	@echo "TEST: Multiple with 1 passed"
	@$(SUCCESS_CMD) "./lab3.a -m -1 1" "Кратно."
	@echo "TEST: Multiple with -1 passed"
	@$(SUCCESS_CMD) "./lab3.a -m 1000000 2" "Кратно."
	@echo "TEST: Large numbers multiple passed"
	@$(SUCCESS_CMD) "./lab3.a -m 999999 3" "Кратно."
	@echo "TEST: Large divisible numbers passed"
	@$(SUCCESS_CMD) "./lab3.a -m 1000000 7" "Некратно."
	@echo "TEST: Large non-divisible numbers passed"
	
test_simple_equations:
	@$(SUCCESS_OFILE) "./lab3.a -q 0.0001 0 2 4" "expected_linear.txt"
	@echo "TEST: Linear equation passed"
	@$(SUCCESS_OFILE) "./lab3.a -q 0.0001 0 5 0" "expected_linear_zero.txt"
	@echo "TEST: Linear equation with zero constant passed"