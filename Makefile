CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g
LDFLAGS =
OBJ = main.o loader.o solver.o ranking.o report.o
.PHONY: all test sanitize clean
all: maze_rank
maze_rank: $(OBJ)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@
$(OBJ): maze.h
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
tests/check: tests/check.c tests/student_tests.c tests/cases.h maze.h loader.o solver.o ranking.o report.o
	$(CC) $(CFLAGS) -I. tests/check.c tests/student_tests.c loader.o solver.o ranking.o report.o $(LDFLAGS) -o $@
test: maze_rank tests/check
	./tests/check
sanitize:
	$(MAKE) clean
	$(MAKE) CFLAGS="$(CFLAGS) -fsanitize=address,undefined -fno-omit-frame-pointer -fno-pie" LDFLAGS="-fsanitize=address,undefined -no-pie" test
clean:
	rm -f *.o maze_rank tests/check
