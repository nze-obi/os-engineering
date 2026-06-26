#include <stdint.h>      
#include "./elf.h"   


int elf_valid(elf_header* elf) {
    return (elf->magic[0] == 0x7F &&
            elf->magic[1] == 'E' &&
            elf->magic[2] == 'L' &&
            elf->magic[3] == 'F');
}









void (*elf_load(uint8_t* file))(){    
//void elf_load(char* file) {

    elf_header* elf = (elf_header*)file;

    if (!elf_valid(elf)) return 0;

    elf_ph* ph = (elf_ph*)(file + elf->phoff);

    for (int i = 0; i < elf->phnum; i++) {

        if (ph[i].type != 1) continue; // PT_LOAD

        uint8_t* src = file + ph[i].offset;
        uint8_t* dst = (uint8_t*)ph[i].vaddr;

        // copy segment
        for (uint32_t j = 0; j < ph[i].filesize; j++) {
            dst[j] = src[j];
        }

        // zero remaining memory (bss)
        for (uint32_t j = ph[i].filesize;
             j < ph[i].memsize;
             j++) {
            dst[j] = 0;
        }
    }




return  (void(*)())elf->entry;
  
//(void(*)())elf->entry;     
//return (void)elf->entry;  
}

























