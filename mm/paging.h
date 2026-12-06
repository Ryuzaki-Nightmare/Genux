#ifndef PAGING_H
#define PAGING_H
#include <pmm.h>

//PAGE BITS

#define P (1ULL << 0)
#define RW (1ULL << 1)
#define US (1ULL << 2)
#define PWT (1ULL << 3)
#define PCD (1ULL << 4)
#define A (1ULL << 5)
#define D (1ULL << 6)
#define PAT (1ULL << 7)
#define G (1ULL<< 8)
#define NX (1ULL << 63)

typedef uint64_t Page_Entry;
typedef struct{
    Page_Entry Entries[512];
}PageTable;

extern void paging();
extern uint64_t pml4;
void init_vmm(void);


#endif
