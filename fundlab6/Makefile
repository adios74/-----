CC=gcc
CFLAGS=-Wall -Werror -Wextra
CLIBS=-lm

SOURCES=lab6.a
TEST_TEMPLATES_DIR=./test_templates
EXECUTABLES=$(SOURCES:.c=.a)
BASH=bash

SUCCESS_CMD=$(BASH) $(TEST_TEMPLATES_DIR)/success_cmd
FAILED_CMD=$(BASH) $(TEST_TEMPLATES_DIR)/failed_cmd
SUCCESS_OFILE=$(BASH) $(TEST_TEMPLATES_DIR)/success_ofile
FAILED_OFILE=$(BASH) $(TEST_TEMPLATES_DIR)/failed_ofile

.PHONY: all test clean

all: $(EXECUTABLES)

lab6.a: lab6.c lab6_func.c lab6.h
	$(CC) $(CFLAGS) lab6.c lab6_func.c $(CLIBS) -o lab6.a

clean:
	rm -f *.a


test: test_valid_epsilon test_invalid_args test_conversion_error test_invalid_epsilon

test_valid_epsilon:
	@$(SUCCESS_OFILE) "./lab6.a 0.0001" "expected_output_0.0001.txt"
	@echo "TEST: Valid epsilon 0.0001 passed"
	@$(SUCCESS_OFILE) "./lab6.a 0.001" "expected_output_0.001.txt"
	@echo "TEST: Valid epsilon 0.001 passed"
	@$(SUCCESS_OFILE) "./lab6.a 0.01" "expected_output_0.01.txt"
	@echo "TEST: Valid epsilon 0.01 passed"

test_invalid_args:
	@$(FAILED_CMD) "./lab6.a" 255 "Неверное количество аргументов."
	@echo "TEST: No arguments passed"
	@$(FAILED_CMD) "./lab6.a 0.0001 0.0002" 255 "Неверное количество аргументов."
	@echo "TEST: Too many arguments passed"

test_conversion_error:
	@$(FAILED_CMD) "./lab6.a abc" 3 "Ошибка перевода строки в число."
	@echo "TEST: String to number conversion error passed"
	@$(FAILED_CMD) "./lab6.a 0.0001abc" 3 "Ошибка перевода строки в число."
	@echo "TEST: Invalid number format passed"

test_invalid_epsilon:
	@$(FAILED_CMD) "./lab6.a 0" 255 "Некорректное значение epsilon."
	@echo "TEST: Zero epsilon passed"
	@$(FAILED_CMD) "./lab6.a -0.0001" 255 "Некорректное значение epsilon."
	@echo "TEST: Negative epsilon passed"