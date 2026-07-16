// Physical memory allocator, for user processes,
// kernel stacks, page-table pages,
// and pipe buffers. Allocates whole 4096-byte pages.

#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "riscv.h"
#include "defs.h"

void freerange(void *pa_start, void *pa_end);

extern char end[]; // first address after kernel.
                   // defined by kernel.ld.

struct run {
  struct run *next;
};

struct {
  struct spinlock lock;
  struct run *freelist;
} kmem;

struct {
  struct spinlock lock;
  char *freelist;
  int nfree;
} ksuper;

#define NSUPERPG 4

void *
superalloc(void)
{
  char *p;

  acquire(&ksuper.lock);
  p = ksuper.freelist;
  if(p){
    ksuper.freelist = *(char **)p;
    ksuper.nfree -= 1;
  }
  release(&ksuper.lock);

  if(p)
    memset(p, 5, SUPERPGSIZE);
  return p;
}

void
superfree(void *pa)
{
  if(((uint64)pa % SUPERPGSIZE) != 0)
    panic("superfree");

  *(char **)pa = ksuper.freelist;
  ksuper.freelist = (char*)pa;
  ksuper.nfree += 1;
}

void
kinit()
{
  char *p;
  int i;

  initlock(&kmem.lock, "kmem");
  initlock(&ksuper.lock, "ksuper");

  freerange(end, (void*)PHYSTOP);

  // Allocate super pages: allocate 2MB physical memory
  ksuper.freelist = 0;
  ksuper.nfree = 0;
  for(i = 0; i < NSUPERPG; i++){
    p = (char *)kalloc();
    if(p == 0)
      panic("kinit: out of memory");
    // Check if the block is super-page aligned
    if(((uint64)p % SUPERPGSIZE) == 0){
      superfree(p);
    } else {
      // Free and try again
      kfree(p);
      i--;
    }
  }
}

void
freerange(void *pa_start, void *pa_end)
{
  char *p;
  p = (char*)PGROUNDUP((uint64)pa_start);
  for(; p + PGSIZE <= (char*)pa_end; p += PGSIZE)
    kfree(p);
}

// Free the page of physical memory pointed at by pa,
// which normally should have been returned by a
// call to kalloc().  (The exception is when
// initializing the allocator; see kinit above.)
void
kfree(void *pa)
{
  struct run *r;

  if(((uint64)pa % PGSIZE) != 0 || (char*)pa < end || (uint64)pa >= PHYSTOP)
    panic("kfree");

  // Fill with junk to catch dangling refs.
  memset(pa, 1, PGSIZE);

  r = (struct run*)pa;

  acquire(&kmem.lock);
  r->next = kmem.freelist;
  kmem.freelist = r;
  release(&kmem.lock);
}

// Allocate one 4096-byte page of physical memory.
// Returns a pointer that the kernel can use.
// Returns 0 if the memory cannot be allocated.
void *
kalloc(void)
{
  struct run *r;

  acquire(&kmem.lock);
  r = kmem.freelist;
  if(r)
    kmem.freelist = r->next;
  release(&kmem.lock);

  if(r)
    memset((char*)r, 5, PGSIZE); // fill with junk
  return (void*)r;
}
