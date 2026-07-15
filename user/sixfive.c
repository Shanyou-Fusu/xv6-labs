#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

void sixfive(int fd)
{
  char c;
  int n;
  char number[1024];
  int len = 0;
  while((n = read(fd, &c, 1)) > 0){
    if(len < 1023 && c >= 48 && c <= 57){
      number[len++] = c;
    } else {
      if(len > 0){
        number[len] = 0;
        int val = atoi(number);
        if(val != 0 && (val % 5 == 0 || val % 6 == 0)){
          printf("%d\n", val);
        }
        len = 0;
      }
    }
  }
  if(len > 0){
    number[len] = 0;
    int val = atoi(number);
    if(val != 0 && (val % 5 == 0 || val % 6 == 0)){
      printf("%d\n", val);
    }
  }
}

int main(int argc, char *argv[])
{
  int fd, i;
  if(argc <= 1){
    sixfive(0);
    exit(0);
  }
  for(i = 1; i < argc; i++){
    if((fd = open(argv[i], 0)) < 0){
      fprintf(2, "sixfive: cannot open %s\n", argv[i]);
      exit(1);
    }
    sixfive(fd);
    close(fd);
  }
  exit(0);
}
