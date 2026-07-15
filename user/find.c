#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

char *exec_cmd;
char **exec_args;
int exec_argc;

void run_exec(char *path)
{
  int pid;
  char *args[32];
  int i;
  for(i = 0; i < exec_argc; i++){
    args[i] = exec_args[i];
  }
  args[i] = path;
  args[i+1] = 0;

  pid = fork();
  if(pid == 0){
    exec(exec_cmd, args);
    fprintf(2, "find: exec %s failed\n", exec_cmd);
    exit(1);
  } else {
    wait(0);
  }
}

void find(char *path, char *target)
{
  char buf[512], *p;
  int fd;
  struct dirent de;
  struct stat st;

  if((fd = open(path, O_RDONLY)) < 0){
    fprintf(2, "find: cannot open %s\n", path);
    return;
  }
  if(fstat(fd, &st) < 0){
    fprintf(2, "find: cannot stat %s\n", path);
    close(fd);
    return;
  }
  if(st.type != T_DIR){
    close(fd);
    return;
  }
  if(strlen(path) + 1 + DIRSIZ + 1 > sizeof buf){
    printf("find: path too long\n");
    close(fd);
    return;
  }

  strcpy(buf, path);
  p = buf + strlen(buf);
  *p++ = '/';
  while(read(fd, &de, sizeof(de)) == sizeof(de)){
    if(de.inum == 0)
      continue;
    if(strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
      continue;
    memmove(p, de.name, DIRSIZ);
    p[DIRSIZ] = 0;
    if(stat(buf, &st) < 0){
      continue;
    }
    if(strcmp(de.name, target) == 0){
      if(exec_cmd){
        run_exec(buf);
      } else {
        printf("%s\n", buf);
      }
    }
    if(st.type == T_DIR){
      find(buf, target);
    }
  }
  close(fd);
}

int main(int argc, char *argv[])
{
  int i;
  if(argc < 3){
    fprintf(2, "Usage: find <directory> <filename> [-exec command args...]\n");
    exit(1);
  }
  exec_cmd = 0;
  exec_argc = 0;
  for(i = 3; i < argc; i++){
    if(strcmp(argv[i], "-exec") == 0){
      if(i + 1 >= argc){
        fprintf(2, "find: -exec requires a command\n");
        exit(1);
      }
      exec_cmd = argv[i+1];
      exec_args = &argv[i+1];
      exec_argc = argc - i - 1;
      break;
    }
  }
  find(argv[1], argv[2]);
  exit(0);
}
