CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g
LDFLAGS =
ifeq ($(OS),Windows_NT)
SHELL := cmd.exe
EXE := .exe
RUN_CHECK := tests\check.exe
else
EXE :=
RUN_CHECK := ./tests/check
endif
OBJ = main.o loader.o solver.o ranking.o report.o
.PHONY: all test sanitize clean
all: maze_rank$(EXE)
maze_rank$(EXE): $(OBJ)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@
$(OBJ): maze.h
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
tests/check$(EXE): tests/check.c tests/student_tests.c tests/cases.h tests/process.h maze.h loader.o solver.o ranking.o report.o
	$(CC) $(CFLAGS) -I. tests/check.c tests/student_tests.c loader.o solver.o ranking.o report.o $(LDFLAGS) -o $@
test: maze_rank$(EXE) tests/check$(EXE)
	$(RUN_CHECK)
sanitize:
ifeq ($(OS),Windows_NT)
	@echo Sanitizers are optional on Windows; use make test locally and GitHub Actions for memory checks.
else
	$(MAKE) clean
	$(MAKE) CFLAGS="$(CFLAGS) -fsanitize=address,undefined -fno-omit-frame-pointer -fno-pie" LDFLAGS="-fsanitize=address,undefined -no-pie" test
endif
clean:
ifeq ($(OS),Windows_NT)
	@if exist *.o del /Q *.o
	@if exist maze_rank.exe del /Q maze_rank.exe
	@if exist tests\check.exe del /Q tests\check.exe
else
	rm -f *.o maze_rank tests/check
endif
