/* A4: Supplied bounded parser; rejects embedded NUL and all unknown bytes. */
#include "maze.h"
static int finish_row(struct Maze *m,int width) {
    if(width<1 || m->rows>=MAX_SIDE || (m->rows && width!=m->cols))return 0;
    m->cols=width;m->cells[m->rows][width]='\0';m->rows++;return 1;
}
int load_maze(const char *path,struct Maze *maze) {
    FILE *in=fopen(path,"rb");if(!in)return 0;
    struct Maze temp={0};int width=0,starts=0,ends=0,ok=1,ch;
    while((ch=fgetc(in))!=EOF) {
        if(ch=='\r'){if(fgetc(in)!='\n'){ok=0;break;}ch='\n';}
        if(ch=='\n') {if(!finish_row(&temp,width)){ok=0;break;}width=0;continue;}
        if(temp.rows>=MAX_SIDE||width>=MAX_SIDE||(ch!='#'&&ch!='.'&&ch!='S'&&ch!='E')){ok=0;break;}
        if(ch=='S'){starts++;temp.sr=temp.rows;temp.sc=width;}if(ch=='E')ends++;
        temp.cells[temp.rows][width++]=(char)ch;
    }
    if(ok && width && !finish_row(&temp,width))ok=0;
    if(ferror(in))ok=0;
    if(fclose(in)!=0)ok=0;
    if(!ok||temp.rows==0||starts!=1||ends!=1)return 0;
    *maze=temp;return 1;
}
