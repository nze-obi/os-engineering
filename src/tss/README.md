1. when a kernel runs, there will be frequent switching from user mode to kernel mode(during interrupt calls), and when kernel finishes running interrupt handler, there is a switch back to user mode. by user mode, i mean user stack address, data segment and code segment where user code runs. by kernel mode, i mean kernel stack address, data and code segments where kernel code runs. so when an interrupt is called the cpu needs to know where to get the kernel stack address, data segment no. and code segment no. it uses tss(task state segment) and the gdt(global descriptor table) for that purpose. it goes to the tss to get the kernel stack address,  and it goes to gdt to get the kernel code and data segment numbers, then it loads these figures into the respective registers(kernel stack address into stack registers and kernel code and data segment figures into code and data segment registers), so that interrupt handlers can now run in kernel mode. after the interrupts have been executed, the cpu returns back to user mode(by default, using the iret in the interrupt handler codes, and the gdt(to get user data and code segment numbers). this is why an inerrupt handler function should have an iret) to continue running user code.   


2. just like you loaded kernel data and code segments into gdt in boot loader, you do it again, but this time, you also include user code and data segments, and the tss segments too. after doing this, you load the gdt size and address: 

static void gdt_flush(void){ 
// to load kernel gdt. 
lgdt asm volatile("lgdt %0" : : "m"(gdt_ptr)); 
} 

then you load the tss size and address: 

void tss_install(uint32_t tss_selector){ 
//to load task register 
asm volatile("ltr %0" : : "r"((uint16_t)tss_selector)); 
} 
after all this is done, you can now switch between kernel and user mode whenever.





