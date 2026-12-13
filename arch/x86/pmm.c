#include  <pmm.h>
/*
 * Physical Memory Manager code
 * Speak no to Vibecode
 *
 **/
#define PAGE_SIZE 4096

void *MemoryMap;
UINTN MemoryMapSize;
UINTN DescriptorSize;
UINT32 DescriptorVersion;
MEMORY_DESCRIPTOR *desc;
uint32_t Type;
uint64_t NumberOfPages;
uint64_t Attribute;
uint8_t NumberPage = 0;

uint64_t total_pages;
uint64_t SizeOfRam = 0;
uint64_t *bitmap = NULL;
int  init_bitmap(void){
    uint64_t full_structs =  MemoryMapSize / DescriptorSize;
     uint64_t pageSize;
    for (uint64_t i = 0; i < full_structs; i++) {

      MEMORY_DESCRIPTOR* desc = (MEMORY_DESCRIPTOR*)((uint8_t*)MemoryMap + (i * DescriptorSize));

        if (desc->Type == 7 || desc->Type == 3 || desc->Type == 4 || desc->Type == 1 || desc->Type == 2) {
         SizeOfRam += desc->NumberOfPages * 4096;
          pageSize =  desc->NumberOfPages * 4096;

        }

    }
  //kprintf("Utilizable Ram in mb: %d MB\n", (uint32_t)(SizeOfRam / (1024 * 1024)));
    total_pages = (pageSize / 4096) / 8;
    for(uint64_t i;i <= total_pages;i++){
    bitmap[i] = i;
    }

}
void bitmap_set(uint64:t bit){
    bitmap[bit / 8] |= (1 << (bit % 8));
}
void bitmap_clear (uint64_t bit) {
    bitmap[bit / 8] &= ~(1 << (bit % 8));
}
uint64_t pmm_alloc(uint64_t Size){
    uint64_t full_structs =  MemoryMapSize / DescriptorSize;
    for (uint64_t i = 0; i < full_structs; i++) {

      MEMORY_DESCRIPTOR* desc = (MEMORY_DESCRIPTOR*)((uint8_t*)MemoryMap + (i * DescriptorSize));

        if (desc->Type == 7 || desc->Type == 3 || desc->Type == 4 || desc->Type == 1 || desc->Type == 2) {
            if(Size <= 4){
                bitmap_set(1);
                return;
            }

        
    }

}
void pmm_free(uint64_t Page,uint64_t Size){

}

void init_pmm(BootInfo Info){
    MemoryMap = (void*) Info.MemoryMap;
    MemoryMapSize =Info.MemoryMapSize;
    DescriptorSize    = Info.DescriptorSize;
    DescriptorVersion = Info.DescriptorVersion;
    desc = (MEMORY_DESCRIPTOR *) MemoryMap;
    Type = desc->Type;
    NumberOfPages = desc->NumberOfPages;
    Attribute = desc->Attribute;
    init_bitmap();
    
    
    uint64_t minha_memoria = pmm_alloc(16); // Alloc 16kb
    //kprintf("%d",minha_memoria);
    pmm_free(minha_memoria, 16); //free 16kb
}
