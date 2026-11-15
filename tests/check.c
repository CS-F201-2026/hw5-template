/* A4: Supplied C behavior checker. POSIX infrastructure is not student work. */
#define _POSIX_C_SOURCE 200809L
#include "maze.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include "cases.h"
void student_tests(void);
static int total,failures;
static int direct_check(int i) {
    const struct Direct *d=&direct_cases[i];struct Maze m;int moves;
    if(!load_maze(d->path,&m)){fprintf(stderr,"  Could not load valid fixture %s\n",d->path);return 1;}
    int solved=solve_maze(&m,&moves);if(solved!=d->solved||moves!=d->moves){fprintf(stderr,"  Expected solved=%d moves=%d, got solved=%d moves=%d\n",d->solved,d->moves,solved,moves);return 1;}
    char grid[500]="";
    for(int r=0;r<m.rows;r++){if(strlen(m.cells[r])>20)return 1;strcat(grid,m.cells[r]);strcat(grid,"\n");}
    if(strcmp(grid,d->grid)){fprintf(stderr,"  Expected grid:\n%s  Actual grid:\n%s",d->grid,grid);return 1;}return 0;
}
static int same_result(const struct Result *a,const struct Result *b){
 return a->name==b->name && a->order==b->order && a->solved==b->solved && a->moves==b->moves && a->maze.rows==b->maze.rows && a->maze.cols==b->maze.cols && a->maze.sr==b->maze.sr && a->maze.sc==b->maze.sc && memcmp(a->maze.cells,b->maze.cells,sizeof a->maze.cells)==0;
}
static int ranking_check(int ignored) {
    (void)ignored;
    struct Result a[20];
    for(int i=0;i<20;i++){memset(&a[i],0,sizeof a[i]);a[i].order=19-i;a[i].solved=i%3!=0;a[i].moves=a[i].solved?i%4:-1;a[i].maze.rows=1;a[i].maze.cells[0][0]=(char)('A'+i);a[i].name="sentinel";}
    struct Result original[20];memcpy(original,a,sizeof a);
    sort_results(a,20);sort_results(NULL,0);
    for(int i=0;i<20;i++){
        int match=-1;for(int j=0;j<20;j++)if(original[j].order==a[i].order)match=j;
        if(match<0||!same_result(&original[match],&a[i]))return 1;
        for(int j=0;j<i;j++)if(a[j].order==a[i].order)return 1;
        if(i){const struct Result *p=&a[i-1],*q=&a[i];if(p->solved<q->solved)return 1;if(p->solved&&q->solved&&p->moves>q->moves)return 1;if(p->solved==q->solved&&(!p->solved||p->moves==q->moves)&&p->order>q->order)return 1;}
    }
    struct Result single=original[0];sort_results(&single,1);return !same_result(&single,&original[0]);
}
static int report_check(int ignored) {
    (void)ignored;FILE *f=tmpfile();if(!f)return 1;
    struct Result a={0};a.name="tiny";a.solved=1;a.moves=1;a.maze.rows=1;strcpy(a.maze.cells[0],"SE");
    struct Result original=a;
    int ok=write_report(f,&a,1);fflush(f);rewind(f);char b[200]={0};size_t n=fread(b,1,sizeof b-1,f);(void)n;fclose(f);
    if(!ok||strcmp(b,"1 SOLVED moves=1 file=tiny\nSE\n\n")||!same_result(&a,&original))return 1;
    f=tmpfile();if(!f)return 1;ok=write_report(f,NULL,0);fflush(f);long size=ftell(f);fclose(f);if(!ok||size!=0)return 1;
    if(access("/dev/full",W_OK)==0){f=fopen("/dev/full","w");if(!f)return 1;setvbuf(f,NULL,_IONBF,0);ok=write_report(f,&a,1);fclose(f);if(ok)return 1;}
    return 0;
}
static int student_check(int unused){(void)unused;student_tests();return 0;}
static int wait_child(pid_t child){int status;pid_t r;do{r=waitpid(child,&status,0);}while(r<0&&errno==EINTR);return r==child&&WIFEXITED(status)?WEXITSTATUS(status):-1;}
static void result(const char *name,int ok){total++;if(!ok)failures++;printf("%s %s\n",ok?"PASS":"FAIL",name);}
static void helper(const char *name,int (*fn)(int),int i){
    FILE *out=tmpfile();if(!out){perror("tmpfile");exit(2);}
    fflush(NULL);pid_t child=fork();
    if(child==0){dup2(fileno(out),STDOUT_FILENO);alarm(8);exit(fn(i));}
    int status=child>0?wait_child(child):-1;rewind(out);int extra=fgetc(out);fclose(out);
    result(name,status==0&&(fn==student_check||extra==EOF));
    if(status!=0)printf("  Helper returned failure or crashed/timed out; inspect its contract and sanitizer messages above.\n");
    if(extra!=EOF&&fn!=student_check)puts("  Unexpected stdout from a computation/report helper.");
}
static void command(const struct Case *c){
    FILE *out=tmpfile(),*err=tmpfile();if(!out||!err){fprintf(stderr,"Checker temporary-file error.\n");exit(2);}
    fflush(NULL);pid_t child=fork();
    if(child==0){dup2(fileno(out),STDOUT_FILENO);dup2(fileno(err),STDERR_FILENO);alarm(8);char *args[24];args[0]="./maze_rank";int n=0;while(c->args[n]){args[n+1]=(char *)c->args[n];n++;}args[n+1]=NULL;execv(args[0],args);_exit(127);}
    int status=child>0?wait_child(child):-1;rewind(out);rewind(err);char actual[32768]={0},diagnostic[4096]={0};size_t n=fread(actual,1,sizeof actual-1,out);size_t e=fread(diagnostic,1,sizeof diagnostic-1,err);fclose(out);fclose(err);
    int ok=status==c->status&&n==strlen(c->expected)&&memcmp(actual,c->expected,n)==0;
    if(c->status==1&&e==0)ok=0;
    if(strstr(diagnostic,"Sanitizer")||strstr(diagnostic,"runtime error:"))ok=0;
    result(c->name,ok);
    if(!ok){printf("  Exit: expected %d, got %d (signal/timeout=-1).\n",c->status,status);if(strcmp(actual,c->expected))printf("  Expected stdout:\n%s  Actual stdout:\n%s\n",c->expected,actual);if(e)printf("  stderr:\n%s\n",diagnostic);}
}
static int flush_check(int ignored){
    (void)ignored;if(access("/dev/full",W_OK)!=0)return 0;
    fflush(NULL);pid_t child=fork();if(child==0){if(!freopen("/dev/full","w",stdout))_exit(126);alarm(8);execl("./maze_rank","maze_rank","examples/short.maze",(char *)NULL);_exit(127);}return child>0&&wait_child(child)==1?0:1;
}
int main(void){
    for(size_t i=0;i<sizeof direct_cases/sizeof *direct_cases;i++)helper(direct_cases[i].path,direct_check,(int)i);
    helper("ranking: ordering, ties, bounds, whole-record preservation",ranking_check,0);
    helper("report: borrowed stream, empty range, I/O errors",report_check,0);
    for(size_t i=0;i<sizeof cases/sizeof *cases;i++)command(&cases[i]);
    helper("CLI detects buffered stdout failure (where /dev/full exists)",flush_check,0);
    helper("your original tests",student_check,0);
    printf("\n%d/%d behavioral checks passed.\n",total-failures,total);
    if(!failures)puts("Required behavior checks passed. This does not assess style, authorship, required algorithm use, or prove correctness for every input.");
    else puts("Fix the reported behavior before submission. A helper failure may also cause several CLI failures.");
    return failures?1:0;
}
