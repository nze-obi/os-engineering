#include <stdint.h>  
#include <stddef.h>  
#include "../general/general.h"  


extern void keyboard_handler(void);
extern void timer_handler(void);
extern void wrongmem_handler(void);
extern void fake_handler(void);
extern void no_interrupt(void);  
extern void in_handler(void);   

//void* memset(void* ptr, int c, size_t size);   
//extern void idt_load(struct idtr_desc* ptr);  


struct idt_desc{ 
uint16_t offset_1; 
uint16_t selector;  
uint8_t zero; 
uint8_t type_attr; 
uint16_t offset_2;  
}__attribute__((packed));  

struct idtr_desc{ 
uint16_t limit; 
uint32_t base; 
}__attribute__((packed));  

struct idt_desc idt[512];  
struct idtr_desc idtr;  

extern void idt_load(struct idtr_desc* ptr);

void idt_zero(){ 
char* v=(char*)0xb8000;
v[0]= 'A';
v[1]= 0x02;
v[2]= 'B';
v[3]= 0x02;
} 



void idt_set(int interrupt_no, void* address, int type){ 
struct idt_desc* desc = &idt[interrupt_no];  
desc->offset_1 = (uint32_t) address & 0x0000ffff; 
desc->selector = 0x08; 
desc->zero = 0x00;  
desc->type_attr = type; 
desc->offset_2 = (uint32_t) address >> 16;  
}  


void idt_init(){ 

outb(0x20, 0x11);
outb(0xA0, 0x11);
outb(0x21, 0x20);
outb(0xA1, 0x28);
outb(0x21, 0x04);
outb(0xA1, 0x02);
outb(0x21, 0x01);
outb(0xA1, 0x01);
outb(0x21, 0x00);
outb(0xA1, 0x00);
asm volatile("sti");  
 
memset(idt, 0, sizeof(idt));  
idtr.limit = sizeof(idt) - 1; 
idtr.base = (uint32_t)idt; 

for(int i=0; i< 512; i++){ 
idt_set(i, no_interrupt, 0x8E);  
}  

idt_set(0, idt_zero,0x8E);  
idt_set(0x21, keyboard_handler,0x8E);
idt_set(0x20, timer_handler,0x8E);
idt_set(5, fake_handler,0x8E);
//idt_set(14, wrongmem_handler, 0x8E);
idt_set(13, wrongmem_handler, 0x8E);
idt_set(1, in_handler, 0xEE);

idt_load(&idtr);    
}  




