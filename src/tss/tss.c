#include <stdint.h>
#define GDT_ENTRIES 6 //0 null, 1 kernel code, 2 kernel data, 3 user code, 4 user data, 5 tss


typedef struct {
uint32_t prev_tss;
uint32_t esp0;
uint32_t ss0;
uint32_t unused[23];
} tss_t;  

tss_t tss= {0};

void tss_init(){
tss.esp0 = 0x00200000;   
// 0x90000;
tss.ss0 = 0x10;
//tss.io_map_base= sizeof(tss_t);
}


void tss_install(uint32_t tss_selector){
//to load task register
asm volatile("ltr %0" : : "r"((uint16_t)tss_selector));
}


typedef struct {
uint16_t limit_low;
uint16_t base_low;
uint8_t base_middle;
uint8_t access;
uint8_t granularity;
uint8_t base_high;
}__attribute__((packed)) gdt_entry_t;



typedef struct {
uint16_t limit;
uint32_t base;
}__attribute__((packed)) gdt_ptr_t;

gdt_entry_t gdt[GDT_ENTRIES];
gdt_ptr_t gdt_ptr;

static void gdt_flush(void){
// to load kernel gdt. lgdt
asm volatile("lgdt %0" : : "m"(gdt_ptr));
}


void gdt_set_gate(int num, uint32_t base, uint32_t limit, uint8_t access, uint8_t gran){

//to  define the gdt values for all the entries(entry 0:null, entry 1:kernel code, entry 2:kernel data, entry 3:user code, entry 4:user data, entry 5:tss,

gdt[num].base_low = (base & 0xFFFF);
gdt[num].base_middle = (base >> 16) & 0xFF;
gdt[num].base_high = (base >> 24) & 0xFF;


gdt[num].limit_low = (limit & 0xFFFF);
gdt[num].granularity = 0;
gdt[num].granularity = (limit >> 16) & 0x0F;
gdt[num].granularity |= gran & 0xF0;
gdt[num].access = access;
}


void gdt_init(void){
//initialize the values for all the gdt entries(calling gdt_set_gate, calling gdt_flush, calling tss_install)

tss_init();

gdt_ptr.limit = (sizeof(gdt_entry_t) * GDT_ENTRIES) - 1;
gdt_ptr.base = (uint32_t)&gdt;



//nul descriptor
gdt_set_gate(0,0,0,0,0);

//kernel_code (0x08) - ring 0
gdt_set_gate(1,0,0xFFFFFFFF,0x9A,0xCF);


//kernel data (0x10) ring 0
gdt_set_gate(2,0,0xFFFFFFFF,0x92,0xCF);

//user code (0x18) ring 3
gdt_set_gate(3,0,0xFFFFFFFF,0xFA,0xCF);

//user data (0x20) ring 3
gdt_set_gate(4,0,0xFFFFFFFF,0xF2,0xCF);

//tss entry (0x28)
uint32_t tss_base = (uint32_t)&tss;
uint32_t tss_limit = sizeof(tss_t) - 1;
gdt_set_gate(5, tss_base, tss_limit, 0x89, 0x40);

//load gdt lgdt
gdt_flush();

//load  tss
tss_install(0x28);
}  







