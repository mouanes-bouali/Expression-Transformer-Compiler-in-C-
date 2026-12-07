CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra

ifeq ($(OS),Windows_NT)
EXEEXT := .exe
RUN_PREFIX :=
else
EXEEXT :=
RUN_PREFIX := ./
endif

.PHONY: all test run clean

all: expression_compiler$(EXEEXT)

expression_compiler$(EXEEXT): src/main.cpp src/Parser.hpp src/Scanner.hpp src/Token.hpp src/ErrorHandler.hpp
	$(CXX) $(CXXFLAGS) -Isrc $< -o $@

parser_tests$(EXEEXT): Tests/TestParser.cpp Tests/catch.hpp src/Parser.hpp src/Scanner.hpp src/Token.hpp src/ErrorHandler.hpp
	$(CXX) $(CXXFLAGS) -Isrc -ITests $< -o $@

scanner_tests$(EXEEXT): Tests/TestScanner.cpp Tests/catch.hpp src/Scanner.hpp src/Token.hpp src/ErrorHandler.hpp
	$(CXX) $(CXXFLAGS) -Isrc -ITests $< -o $@

test: parser_tests$(EXEEXT) scanner_tests$(EXEEXT)
	$(RUN_PREFIX)parser_tests$(EXEEXT)
	$(RUN_PREFIX)scanner_tests$(EXEEXT)

run: all
	@echo "Running the compiler with examples.txt as standard input:"
	$(RUN_PREFIX)expression_compiler$(EXEEXT) < examples.txt

ifeq ($(OS),Windows_NT)
clean:
	-del /Q expression_compiler.exe parser_tests.exe scanner_tests.exe
else
clean:
	rm -f expression_compiler parser_tests scanner_tests
endif
