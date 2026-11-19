/* A4: Supplied process/timeout support; no shell command interpolation. */
#ifndef HW5_PROCESS_H
#define HW5_PROCESS_H
#ifdef _WIN32
#include <windows.h>
#include <io.h>
#include <fcntl.h>
#define PROGRAM "./maze_rank.exe"
#define CHECKER "./tests/check.exe"
/* Quote an argument using Windows C-runtime backslash/quote rules. */
static int quote_arg(char **dst,size_t *left,const char *s) {
#define PUT(c) do{if(*left<2)return 0;*(*dst)++=(c);--*left;}while(0)
    PUT('"');
    while(*s){size_t n=0;while(*s=='\\'){n++;s++;}
        if(*s=='"'){for(size_t i=0;i<2*n+1;i++)PUT('\\');PUT(*s++);}
        else if(!*s){for(size_t i=0;i<2*n;i++)PUT('\\');break;}
        else{for(size_t i=0;i<n;i++)PUT('\\');PUT(*s++);}}
    PUT('"');PUT(' ');**dst='\0';return 1;
#undef PUT
}
static int run_child(char *const args[],FILE *out,FILE *err) {
    char cmd[16000]={0},*p=cmd;size_t left=sizeof cmd;
    for(int i=0;args[i];i++)if(!quote_arg(&p,&left,args[i]))return -1;
    if(fflush(NULL))return -1;
    _setmode(_fileno(out),_O_TEXT);_setmode(_fileno(err),_O_TEXT);
    HANDLE process=GetCurrentProcess(),oh=NULL,eh=NULL;
    if(!DuplicateHandle(process,(HANDLE)_get_osfhandle(_fileno(out)),process,&oh,0,TRUE,DUPLICATE_SAME_ACCESS))return -1;
    if(!DuplicateHandle(process,(HANDLE)_get_osfhandle(_fileno(err)),process,&eh,0,TRUE,DUPLICATE_SAME_ACCESS)){CloseHandle(oh);return -1;}
    SECURITY_ATTRIBUTES sa={sizeof sa,NULL,TRUE};
    HANDLE input=CreateFileA("NUL",GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE,&sa,OPEN_EXISTING,0,NULL);
    STARTUPINFOA si={0};PROCESS_INFORMATION pi={0};si.cb=sizeof si;si.dwFlags=STARTF_USESTDHANDLES;si.hStdOutput=oh;si.hStdError=eh;si.hStdInput=input;
    int created=input!=INVALID_HANDLE_VALUE&&CreateProcessA(args[0],cmd,NULL,NULL,TRUE,0,NULL,NULL,&si,&pi);
    CloseHandle(oh);CloseHandle(eh);if(input!=INVALID_HANDLE_VALUE)CloseHandle(input);
    if(!created)return -1;
    DWORD status=0;DWORD waited=WaitForSingleObject(pi.hProcess,8000);
    if(waited!=WAIT_OBJECT_0){TerminateProcess(pi.hProcess,124);WaitForSingleObject(pi.hProcess,INFINITE);status=124;}
    else if(!GetExitCodeProcess(pi.hProcess,&status))status=124;
    CloseHandle(pi.hThread);CloseHandle(pi.hProcess);
    return status>255||status==124?-1:(int)status;
}
#else
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#define PROGRAM "./maze_rank"
#define CHECKER "./tests/check"
static int run_child(char *const args[],FILE *out,FILE *err) {
    if(fflush(NULL))return -1;
    pid_t child=fork();if(child==0){dup2(fileno(out),STDOUT_FILENO);dup2(fileno(err),STDERR_FILENO);alarm(8);execv(args[0],args);_exit(127);}
    if(child<0)return -1;
    int status;pid_t r;do{r=waitpid(child,&status,0);}while(r<0&&errno==EINTR);
    return r==child&&WIFEXITED(status)?WEXITSTATUS(status):-1;
}
#endif
#endif
