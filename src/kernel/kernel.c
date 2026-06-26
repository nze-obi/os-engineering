#include <stdint.h>  
#include <stddef.h>  
#include "../drivers/disk.h"  
#include "../fs/fs.h"  
#include "../general/general.h"  
#include "../paging/paging.h"   
#include "../scheduler/process.h"    
#include "../elf/elf.h"      


void kheap_init();   
void idt_init();  

void gdt_init(void);
extern file_allocation_table fat[200];  
extern root_dir root[80];

void buffer_init(); 
static struct paging_4gb_chunk* kernel_chunk = 0;  


void kernel_start(){  

kheap_init();   


gdt_init();

idt_init(); 

kernel_chunk = paging_new_4gb(PAGING_IS_WRITABLE | PAGING_IS_PRESENT | PAGING_ACCESS_FROM_ALL);  

paging_switch(paging_4gb_chunk_get_directory(kernel_chunk)); 


////paging_set(paging_4gb_chunk_get_directory(kernel_chunk), (void*)0xB8000, (uint32_t)0xB8000 | PAGING_ACCESS_FROM_ALL | PAGING_IS_PRESENT | PAGING_IS_WRITABLE);  
buffer_init(); 

enable_paging();  

fs_init();  

display_init();   


int clust = create_file("davidob", 1);  

char buf[512];  
for(int i=0; i< 512; i++){  
buf[i] = 0;    
}  
//buf[0]='G'; 
//buf[1]='H';   
//writefile_data("davidob", h);   
disk_read_sector(300, 9, buf);
char* h=buf;  
//char* res= readfile_data("davidob"); 
//'0' + 7  
//char* eo = (char*)0xB8000;
//eo[44] = res[0];
//eo[45] = 0x02;       // Attribute
//eo[46] = res[1];
//eo[47] = 0x02;




void (*entry)() = elf_load(h);    
entry();    



asm volatile("sti");   



//enter_user_mode();   


////asm volatile("sti");




while(1);  
}   






//void kernel_start() {
//
//    kheap_init();
//    gdt_init();
//
//    kernel_chunk = paging_new_4gb(PAGING_IS_WRITABLE | PAGING_IS_PRESENT | PAGING_ACCESS_FROM_ALL);
//    paging_switch(paging_4gb_chunk_get_directory(kernel_chunk));
//    enable_paging();
//
//
//
//    idt_init();   // AFTER paging
//
//    fs_init();    // now safe (memory + paging ready)
//
//    struct process* x = process_init();
//
//    asm volatile("sti");  // enable interrupts LAST
//
//    enter_user_mode();
//
//    while(1);
//}





