/* A4: Supplied practice tests, not the complete grading suite. */
#include "maze.h"
#include <assert.h>
#include <string.h>
void student_tests(void);
int main(void) {
    struct Maze m;int moves;
    assert(load_maze("examples/short.maze",&m));
    assert(solve_maze(&m,&moves)==1 && moves==2);
    assert(strcmp(m.cells[0],"SoE")==0);
    assert(load_maze("examples/blocked.maze",&m));
    struct Maze original=m;
    assert(solve_maze(&m,&moves)==0 && moves==-1);
    assert(memcmp(m.cells,original.cells,sizeof m.cells)==0);
    struct Result a[3]={{.name="blocked",.order=0,.solved=0,.moves=-1},
                        {.name="long",.order=1,.solved=1,.moves=9},
                        {.name="short",.order=2,.solved=1,.moves=2}};
    sort_results(a,3);assert(strcmp(a[0].name,"short")==0 && strcmp(a[2].name,"blocked")==0);
    sort_results(NULL,0);
    student_tests();puts("Practice tests passed.");return 0;
}
