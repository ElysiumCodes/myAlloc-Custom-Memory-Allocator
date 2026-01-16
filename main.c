
#include<stdio.h>
#include "my_allocator.h"
int main(void) {
  int *a = myAlloc(sizeof(int));
  printf("Writting into Heap chunk\n");
  *a = 42;
  myFree(a);

  return 0;
}
