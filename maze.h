#ifndef MAZE_H
#define MAZE_H
#include <stdio.h>
#define MAX_SIDE 20
#define MAX_MAZES 20
struct Maze { int rows, cols; char cells[MAX_SIDE][MAX_SIDE+1]; int sr, sc; };
struct Result { const char *name; int order; int solved; int moves; struct Maze maze; };
/* Supplied: reads one rectangular maze, 1..20 rows/columns, one S and E.
   Returns 1 on success, 0 on invalid/unreadable input. Closes its own file. */
int load_maze(const char *path, struct Maze *maze);
/* Preconditions: maze is valid, writable and freshly loaded; non-NULL moves.
   On success mark the found route's '.' cells 'o', set moves to edge count.
   On failure preserve cells and set moves=-1. No I/O. */
int solve_maze(struct Maze *maze, int *moves);
/* Preconditions: 0<=count<=20, results is writable for count records
   (may be NULL if count=0). Sort whole records using insertion sort. */
void sort_results(struct Result results[], int count);
/* Preconditions: valid results and writable out; count0..20. No mutation.
   Returns 1 if all output succeeds, otherwise 0. */
int write_report(FILE *out, const struct Result results[], int count);
#endif
