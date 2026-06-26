#ifndef PROCESS_H   
#define PROCESS_H   
#include <stddef.h>
#include <stdint.h>

extern uint32_t pid;   



#define PEACHOS_MAX_PROCESSES 12

#define PEACHOS_PROGRAM_VIRTUAL_ADDRESS 0x400000
#define PEACHOS_USER_PROGRAM_STACK_SIZE 1024 * 16
#define PEACHOS_PROGRAM_VIRTUAL_STACK_ADDRESS_START 0x3FF000
#define PEACHOS_PROGRAM_VIRTUAL_STACK_ADDRESS_END PEACHOS_PROGRAM_VIRTUAL_ADDRESS_START - PEACHOS_USER_PROGRAM_STACK_SIZE

#define USER_DATA_SEGMENT 0x23
#define USER_CODE_SEGMENT 0x1b


struct registers{ 

uint32_t edi;  
uint32_t esi; 
uint32_t ebp;  
uint32_t ebx;   
uint32_t edx;  
uint32_t ecx;  
uint32_t eax;  

uint32_t ip; 
uint32_t cs;  
uint32_t flags;  
uint32_t esp;   
uint32_t ss;  
}__attribute__((packed));       

struct task{  
struct paging_4gb_chunk* page_directory;  
struct registers registers;  
struct task* next;  
struct task* prev;    

};   



struct task* task_new();
struct task* task_current();
struct task* task_get_next();
int task_free(struct task* task);



struct process
{
    // The process id
    uint16_t id;

    char filename[108];

    // The main process task
    struct task* task;

    // The memory (malloc) allocations of the process
    void* allocations[1024];

    // The physical pointer to the process memory.
    void* ptr;

    // The physical pointer to the stack memory
    void* stack;

    // The size of the data pointed to by "ptr"
    uint32_t size;

};



//struct process {
//uint32_t esp;
//uint32_t ebp;
////uint32_t eip;
//uint32_t* page_directory;
//uint8_t avl;
//uint8_t skip;
//uint32_t* stack;
//uint32_t id;   
//struct registers registers;   
//struct process* next;
//}__attribute__((packed));
//
//
//extern struct process* current_process;
//extern struct process processes[10];   
//struct process* create_process( void (*func_ptr)(void), char* filename, uint32_t p);    
//void process_init();   






#endif   



