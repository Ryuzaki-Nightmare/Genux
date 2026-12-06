#include <paging.h>
#include <stdint.h>


void init_vmm(void){
    paging();
    uint64_t pml4_phy = pml4;
    //PageTable pdpt = (PageTable*)pml4_phy;
    //PageTable pdpt_phy = pdpt[0];
    kprintf("%d",pml4_phy);
      //kprintf("A");
}

