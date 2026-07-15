#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"
#include "kernel/riscv.h"

int
main(int argc, char *argv[])
{
  char *p;
  int i, n;
  char *marker = "This may help.";
  int marker_len = strlen(marker);

  for(n = 1; n < 1000; n++) {
    if((p = sbrk(4096)) == (char*)0xffffffffffffffffL)
      break;
    for(i = 0; i < 4096 - marker_len; i++) {
      if(memcmp(p + i, marker, marker_len) == 0) {
        printf("%s\n", p + i + 16);
        exit(0);
      }
    }
  }

  exit(1);
}
