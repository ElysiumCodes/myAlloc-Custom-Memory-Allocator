
#include<stdio.h>
#include<unistd.h>
#include<sys/mman.h>

#define HEAP_SIZE 4096
#define ALIGNTO8(x) (((x)+7) & ~7)

typedef struct block{
  size_t size;
  int free;
  struct block *next;
}block_t;
static block_t *heapStart = NULL;



static void heapInit(void){
  heapStart = mmap(NULL, HEAP_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0); 
  printf("Initializing Heap\n");
  block_t *curr = heapStart;
  curr->size = HEAP_SIZE - sizeof(block_t);
  curr->free = 1;
  curr->next = NULL;
}

static void split(block_t *curr, size_t size){
  printf("Splitting heap into chunk\n");
  block_t *newBlock = (block_t*)((char*)curr + size + sizeof(block_t));
  newBlock->size = curr->size - size - sizeof(block_t);
  newBlock->next = curr->next;
  newBlock->free = 1;

  curr->size = size;
  curr->next = newBlock;
  curr->free = 0;
}

void* myAlloc(size_t size){
  if(!heapStart)
    heapInit();
  printf("myAlloc called\n");
  size = ALIGNTO8(size);
  block_t *curr = heapStart;

  while (curr) {
    if (curr->free && curr->size >= size) {
       
      if (curr->size >= size + sizeof(block_t) + 8)
        split(curr, size);
      else
        curr->free = 0;
        
    return (char*) curr + sizeof(block_t);
    }
    curr = curr->next;
  }

  return NULL;
}

void myFree(void *ptr) {
  printf("myFree called\n");
  if (!ptr) return;
  block_t *curr = (block_t *)((char*)ptr - sizeof(block_t));
  curr->free = 1;

  while(curr->next && curr->next->free){
    curr->size = curr->size + sizeof(block_t) + curr->next->size;
    curr->next = curr->next->next;
  }
}

