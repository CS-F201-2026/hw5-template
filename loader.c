/* A4: Supplied parser. Students may use it unchanged. */
#include "maze.h"
#include <string.h>
int load_maze(const char *path, struct Maze *maze) {
    FILE *in=fopen(path,"rb"); if(!in)return 0;
    struct Maze temp={0}; char line[MAX_SIDE+4]; int starts=0,ends=0,ok=1;
    while(fgets(line,sizeof line,in)) {
        size_t n=strlen(line);
        if(n && line[n-1]=='\n')line[--n]='\0';
        if(n && line[n-1]=='\r')line[--n]='\0';
        if(n<1 || n>MAX_SIDE || temp.rows>=MAX_SIDE || (temp.rows && (int)n!=temp.cols)){ok=0;break;}
        temp.cols=(int)n;
        for(int c=0;c<(int)n;c++) {
            char v=line[c];if(v!='#'&&v!='.'&&v!='S'&&v!='E'){ok=0;break;}
            if(v=='S'){starts++;temp.sr=temp.rows;temp.sc=c;}if(v=='E')ends++;
            temp.cells[temp.rows][c]=v;
        }
        temp.cells[temp.rows][n]='\0';temp.rows++;
        if(!ok)break;
    }
    if(ferror(in))ok=0;
    if(fclose(in)!=0)ok=0;
    if(!ok||temp.rows==0||starts!=1||ends!=1)return 0;
    *maze=temp;return 1;
}
