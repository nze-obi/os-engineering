elf defines executable file structure for loading programs into memory and linking them. an elf file is made of the elf header: typedef struct {
    uint8_t  magic[4];
    uint8_t  bits;
    uint8_t  endian;
    uint8_t  version;
    uint8_t  abi;
    uint8_t  padding[8];
    uint16_t type;
    uint16_t machine;
    uint32_t version2;
    uint32_t entry;
    uint32_t phoff;
    uint32_t shoff;
    uint32_t flags;
    uint16_t ehsize;
    uint16_t phentsize;
    uint16_t phnum;
} __attribute__((packed)) elf_header; the program header table: typedef struct {
    uint32_t type;
    uint32_t offset;
    uint32_t vaddr;
    uint32_t paddr;
    uint32_t filesize;
    uint32_t memsize;
    uint32_t flags;
    uint32_t align;
} __attribute__((packed)) elf_ph;
, and the program executable code. .

1. after an executable file(elf file) is loaded from disk, you check if the file is an elf file(if it has an elf signature(elf->magic[0] == 0x7F &&
            elf->magic[1] == 'E' &&
            elf->magic[2] == 'L' &&
            elf->magic[3] == 'F');)) just like the bootloader has its signature(dw AA55), an elf file also has its. elf_header* elf = (elf_header*)file;

    if (!elf_valid(elf)) return; 

2. if it is an elf file, you then pass the file into the elf loader.:
A. you get the address of the program header table in the file(elf_ph* ph = (elf_ph*)(file + elf->phoff);). the program header table contains information about the program segments(.data, .bss, .rodata, .text, e.t.c). this is what an entry in the program table array is made of: typedef struct {
    uint32_t type;
    uint32_t offset;
    uint32_t vaddr;
    uint32_t paddr;
    uint32_t filesize;
    uint32_t memsize;
    uint32_t flags;
    uint32_t align;
} __attribute__((packed)) elf_ph;  each entry represents a segment(.bss, or .text, or .data, e.t.c) 

B. then you loop though the program header table for the entry(segment) that is to be loaded into memory and executed(loadable segment)    
   if the program header entry type(ph[i]->entry) is 1, it is a loadable segment: for (int i = 0; i < elf->phnum; i++) {

        if (ph[i].type != 1) continue; // PT_LOAD  
C. the part of the segment that is to be loaded is at the address ph[i]->offset. the address there the ph[i]->offset content is to be copied to in memory is the ph[i].vaddr. uint8_t* src = file + ph[i].offset;
        uint8_t* dst = (uint8_t*)ph[i].vaddr;

D. then you copy the data in ph[i]->offset, intomthe address in ph[i].vaddr: 
        //copy segment 
for (uint32_t j = 0; j < ph[i].filesize; j++) {
            dst[j] = src[j];
        }

        // zero remaining memory (bss)
        for (uint32_t j = ph[i].filesize;
             j < ph[i].memsize;
             j++) {
            dst[j] = 0;
        } 




E. after coping the parts of the elf file to be executed(the offset address of the loadable segment) into the moeory address where it is to be executed(ph[i].vaddr), you jump to that address in memory and execute. nb: that address in memory(ph[i].vaddr) is the same as elf->entry. so you jump to the elf->entry address and exectute there: // jump to entry point
    void (*entry)() = (void(*)())elf->entry;
    entry();   













