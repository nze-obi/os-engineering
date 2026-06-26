#ifndef ELF_H
#define ELF_H

#include <stdint.h>

typedef struct {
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
} __attribute__((packed)) elf_header;

typedef struct {
    uint32_t type;
    uint32_t offset;
    uint32_t vaddr;
    uint32_t paddr;
    uint32_t filesize;
    uint32_t memsize;
    uint32_t flags;
    uint32_t align;
} __attribute__((packed)) elf_ph;

int elf_valid(elf_header* elf); 

//uint32_t elf_load(uint8_t* file);    
void (*elf_load(uint8_t* file))();    



#endif
