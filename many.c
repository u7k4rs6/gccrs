// many N cmd args...: run cmd N times with posix_spawn, count signals and failures
#define _GNU_SOURCE
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/wait.h>
extern char **environ;
int main(int c,char**v){long n=atol(v[1]),sig=0,bad=0;posix_spawn_file_actions_t a;posix_spawn_file_actions_init(&a);
posix_spawn_file_actions_addopen(&a,1,"/dev/null",O_WRONLY,0);posix_spawn_file_actions_addopen(&a,2,"/dev/null",O_WRONLY,0);
for(long i=0;i<n;i++){pid_t p;int s;if(posix_spawn(&p,v[2],&a,0,v+2,environ)){bad++;continue;}waitpid(p,&s,0);if(WIFSIGNALED(s))sig++;else if(WEXITSTATUS(s))bad++;}
printf("runs=%ld signals=%ld failed=%ld\n",n,sig,bad);}
