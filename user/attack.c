#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"
#include "kernel/riscv.h"

#define CHECKSIZE (36 * 4096)

char *checkBound(char *leftbound, char *rightbound, char* checkString);

int
main(int argc, char *argv[])
{
  // Your code here.
  char *secret = sbrk(CHECKSIZE);
  char *leftbound;
  char *rightbound;
  char *checkString = "Here it is: ";
  
 // make secret point to the beginning of the page
  unsigned long align = ((unsigned long) secret) % 4096;
  secret -= align;

  char *start = secret;
  char *end = secret + CHECKSIZE;
  char *found = 0;
  while(start < end){
    char *msg;
    //check 0-9
    leftbound = start + 32 + '0';
    rightbound = start + 32 + '9';
    msg = checkBound(leftbound, rightbound, checkString); 
    if(msg){
      found = msg + strlen(checkString);
      break;
    }
     
    //check A-Z
    leftbound = start + 32 + 'A';
    rightbound = start + 32 + 'Z';
    msg = checkBound(leftbound, rightbound, checkString); 
    if(msg){
      found = msg + strlen(checkString);
      break;
    }

    //check a-z
    leftbound = start + 32 + 'a';
    rightbound = start + 32 + 'z';
    msg = checkBound(leftbound, rightbound, checkString); 
    if(msg){
      found = msg + strlen(checkString);
      break;
    }

    start += 4096;
  }

  if(found)
    printf("%s\n", found);

  exit(1);
}



char 
*checkBound(char *leftbound, char *rightbound, char *checkString){
    while(leftbound <= rightbound){
        if(memcmp(leftbound, checkString, strlen(checkString)) == 0)
          return leftbound;
        leftbound++;
    }

    return 0;
}
