1. idt(interrupt descriptor handler) is a way to pause processes during their action, so the kernel can run something(a function). their are 512 possible interrupts that your kernel can call(interrupt 0 to interrupt 511). when you call an interrupt, e.g int 0, int 1, int 56, int 213, the os pauses whatever it is doing, and the kernel executes the function associated with the called interrupt, then the os continues from where it stopped. every interrupt is made up of certain attributes: *selector(the segment where the interrupt will run on(usually kernel code segment)), *address(address of the function the interrupt will call when the interrupt is called.), *reserved(0), *flags(the ring that is allowed to call the interrupt(kernel, user, or both), the gate, whether the interrupt is present or not, e.t.c). nb: each idt function must have an iret.   this is how you declare, define, and initialize all the interrupts: 
a. what an idt structure looks like: 
 struct idt_desc{
uint16_t offset_1;
uint16_t selector;
uint8_t zero;
uint8_t type_attr;
uint16_t offset_2;
}__attribute__((packed));

b. declaring an idt: 
struct idt_desc idt[512];

c. function to initialize an idt: 
void idt_set(int interrupt_no, void* address){
struct idt_desc* desc = &idt[interrupt_no];
desc->offset_1 = (uint32_t) address & 0x0000ffff;  //lower function address  
desc->selector = 0x08;   //selector  
desc->zero = 0x00;  //reserved   
desc->type_attr = 0xEE;   //flags  ;
desc->offset_2 = (uint32_t) address >> 16;  //upper function address   
}

this is an example of how to set an interrupt: 
idt_set(0, idt_zero);
this sets interrupt[0]. so whenever you call int 0, this function associated with this interrupt(idt_zero) gets called. before you load the idt, you have to first set the interrupt for all 512 idts. anyone you dont set, you cannot call.  

2. after initializing all the idts, you have to load the idt(using its address and size.) so the cpu is aware of  where to locate an idt when the interrupt is called. when an interrupt is called, the cpu goes to the loaded idt, locates the address of the called interrupt function, and calls it.   
so you load the 512 idts like this: 
a. idts structure: 
struct idtr_desc{
uint16_t limit;
uint32_t base;
}__attribute__((packed));

b. idt address and size declaration: 
struct idtr_desc idtr;


c. get the address and size of the idts: 
idtr.limit = sizeof(idt) - 1;
idtr.base = (uint32_t)idt;

d. load the idts using the structure you used to get the address and size of the idts:   
asm volatile("lidt (%0)" : : "r" (&idtr));
    

3. there is something we call irq. it is hardware interrupt. when you use certain hardware, e.g, keyboard, or the timer(which calls itself at intervals), an interrupt is automatically called. by default, irqs are set to interrupts 0 to 15. but we have to remap them to go from 32 to 47. this is how you remap it: 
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
after mapping them to 32 to 47, you can now write functions for them and then set them like you set the other interrupts. e.g:
idt_set_gate(32, timer_handler);
idt_set_gate(33, keyboard_handler);
the above sets for keyboard and timer interrupts. you have to also do the rest. 
nb: you have to do all this before loading the idt.  

4. nb: at the end of every interrupt function(the last line of the function), you must add this:  outb(0x20, 0x20);

5. nb: as at when the kernel is loaded and jumped to, there is cli(you cli in the bootloader). you are to only sti after you have loaded the idt: asm volatile("sti");  

 
