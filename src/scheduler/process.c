#include "./process.h"
void* kzalloc(size_t size);
void kfree(void* ptr);
#include "../idt/idt.h"
#include "../general/general.h"
#include "../paging/paging.h"   

void taskB(){
volatile char* video = (char*)0xB8000;
//video[0] = 'B';

//video[1] = 0x02;
//asm volatile("int $5");
//while(1);
while(1){
video[0] = 'B';

video[1] = 0x02;
}
}


// The current task that is running
struct task* current_task = 0;

// Task linked list
struct task* task_tail = 0;
struct task* task_head = 0;

int task_init(struct task* task);


struct task* task_current()
{
    return current_task;
}

struct task* task_new()
{
    int res = 0;
    struct task* task = kzalloc(sizeof(struct task));
    if (!task)
    {
        res = -1;
        goto out;
    }

    res = task_init(task);
    if (res != 0)
    {
        goto out;
    }

    if (task_head == 0)
    {
        task_head = task;
        task_tail = task;
        goto out;
    }

    task_tail->next = task;
    task->prev = task_tail;
    task_tail = task;

out:    
    if (res != 0)
    {
        task_free(task);
        return task;
    }

    return task;
}

struct task* task_get_next()
{
    if (!current_task->next)
    {
        return task_head;
    }

    return current_task->next;
}

static void task_list_remove(struct task* task)
{
    if (task->prev)
    {
        task->prev->next = task->next;
    }

    if (task == task_head)
    {
        task_head = task->next;
    }

    if (task == task_tail)
    {
        task_tail = task->prev;
    }

    if (task == current_task)
    {
        current_task = task_get_next();
    }
}

int task_free(struct task* task)
{
    paging_free_4gb(task->page_directory);
    task_list_remove(task);

    // Finally free the task data
    kfree(task);
    return 0;
}

int task_init(struct task* task)
{
    memset(task, 0, sizeof(struct task));
    // Map the entire 4GB address space to its self
    task->page_directory = paging_new_4gb(PAGING_IS_PRESENT | PAGING_ACCESS_FROM_ALL);
    if (!task->page_directory)
    {
        return -1;
    }

    task->registers.ip = PEACHOS_PROGRAM_VIRTUAL_ADDRESS;
    task->registers.ss = USER_DATA_SEGMENT;
    task->registers.esp = PEACHOS_PROGRAM_VIRTUAL_STACK_ADDRESS_START;

    return 0;
}



//heyyyyyyyyyyyyyyyyyyyyyyyyyyy
struct process* current_process = 0;

static struct process* processes[PEACHOS_MAX_PROCESSES] = {};

static void process_init(struct process* process)
{
    memset(process, 0, sizeof(struct process));
}

struct process* process_current()
{
    return current_process;
}

int process_get(int process_id)
{
    if (process_id < 0 || process_id >= PEACHOS_MAX_PROCESSES)
    {
        return -EINVARG;
    }

    return processes[process_id];
}

static int process_load_binary(const char* filename, struct process* process)
{
    int res = 0;
    //int fd = fopen(filename, "r");
    //if (!fd)
    //{
     //   res = -EIO;
      //  goto out;
   // }

    //struct file_stat stat;
    //res = fstat(fd, &stat);
    //if (res != PEACHOS_ALL_OK)
    //{
    //    goto out;
    //}

    //void* program_data_ptr = kzalloc(1);
    //if (!program_data_ptr)
    //{
    //    res = -ENOMEM;
    //    goto out;
    //}

    //if (fread(program_data_ptr, stat.filesize, 1, fd) != 1)
    //{
    //    res = -EIO;
    //    goto out;
    //}

    process->ptr = &taskB;   
    process->size = sizeof(taskB);

out:
    //fclose(fd);
    return res;
}
static int process_load_data(const char* filename, struct process* process)
{
    int res = 0;
    res = process_load_binary(filename, process);
    return res;
}

int process_map_binary(struct process* process)
{
    int res = 0;
    paging_map_to(process->task->page_directory->directory_entry, (void*) PEACHOS_PROGRAM_VIRTUAL_ADDRESS, process->ptr, paging_align_address(process->ptr + process->size), PAGING_IS_PRESENT | PAGING_ACCESS_FROM_ALL | PAGING_IS_WRITABLE);
    return res;
}
int process_map_memory(struct process* process)
{
    int res = 0;
    res = process_map_binary(process);
    return res;
}

int process_load_for_slot(const char* filename, struct process** process, int process_slot)
{
    int res = 0;
    struct task* task = 0;
    struct process* _process;
    void* program_stack_ptr = 0;

    if (process_get(process_slot) != 0)
    {
        res = -EISTKN;
        goto out;
    }

    _process = kzalloc(sizeof(struct process));
    if (!_process)
    {
        res = -ENOMEM;
        goto out;
    }

    process_init(_process);
    res = process_load_data(filename, _process);
    if (res < 0)
    {
        goto out;
    }

    program_stack_ptr = kzalloc(PEACHOS_USER_PROGRAM_STACK_SIZE);
    if (!program_stack_ptr)
    {
        res = -ENOMEM;
        goto out;
    }

    //strncpy(_process->filename, filename, sizeof(_process->filename));
    _process->stack = program_stack_ptr;
    _process->id = process_slot;

    // Create a task
    task = task_new(_process);
    //if (ERROR_I(task) == 0)
   // {
   //     res = ERROR_I(task);
   // }

    _process->task = task;

    res = process_map_memory(process);
    if (res < 0)
    {
        goto out;
    }

    *process = _process;

    // Add the process to the array
    processes[process_slot] = _process;

out:
    if (ISERR(res))
    {
        if (_process && _process->task)
        {
            task_free(_process->task);
        }

       // Free the process data
    }
    return res;

}



































//#include <stdint.h>
//#include <stddef.h>
//#include "../idt/idt.h"  
//#include "../general/general.h"
//#include "./process.h"   
//#include "../elf/elf.h"   
//#include "../fs/fs.h"   
//void* kzalloc(size_t size);
//void kfree(void* ptr);
//extern char input_buffer[128];
//uint32_t pid = 0;   
//
//struct process processes[10];    
//struct process* current_process;
//struct process oo; 
//extern void shell();  
//
//void taskA(){
//volatile char* video = (char*)0xB8000;
////video[0] = 'A';
//
////video[1] = 0x02;
////asm volatile("int $5");
//while(1){  
//video[0] = 'A';
//
//video[1] = 0x02;
//}  
////while(1);  
//}
//
//
//void taskB(){
//volatile char* video = (char*)0xB8000;
////video[0] = 'B';
//
////video[1] = 0x02;
////asm volatile("int $5");
////while(1);
//while(1){  
//video[0] = 'B';
//
//video[1] = 0x02;
//}
//}
//
//
//void taskC(){
//volatile char* video = (char*)0xB8000;
//video[0] = 'C';
//
//video[1] = 0x02;
//////asm volatile("int $5");
////while(1);
//}
//
//
//void taskD(){
//volatile char* video = (char*)0xB8000;
//video[0] = 'D';
//
//video[1] = 0x02;
////asm volatile("int $5");
////while(1);
//}
////int n= 4; 
//
//
//
//struct process* create_process( void (*func_ptr)(void), char* filename, uint32_t p){  
////char* file_data= readfile_data(filename);
////void (*entry)() = elf_load(file_data);
// 
//int y;
//for(int i= 0; i<10; i++){  
//if(processes[i].avl == 0){ 
//processes[i].stack = kzalloc(1);    
//processes[i].esp = (uint32_t)(processes[i].stack + 4096);    
//processes[i].ebp = processes[i].esp;      
////processes[i].eip = (uint32_t)func_ptr;  
////processes[i].eip = (uint32_t)entry;
//processes[i].page_directory = 0;  
//processes[i].avl = 1;  
//processes[i].skip= 1;  
//processes[i].registers.ip = (uint32_t)func_ptr;   
//processes[i].registers.ss= (uint32_t)0x23;      
//processes[i].registers.cs= (uint32_t)0x1B;   
//processes[i].registers.ep=(uint32_t)p;  
//processes[i].registers.flags=(uint32_t)0x202;      
//processes[i].next = 0; 
//processes[i].id = pid;   
//pid++;     
//
//for(int j=i+1; j<10-i; j++){ 
//if(processes[j].avl ==1){ 
//processes[i].next = &processes[j];   
//break;     
//}  
//}   
//  
//if(processes[i].next == 0){  
//for(int k=0; k<i; k++){ 
//if(processes[k].avl ==1){ 
//processes[i].next = &processes[k];   
//break;  
//}   
//}   
//}   
//
//for(int d=i-1; d>=0; d--){ 
//if(processes[d].avl ==1){ 
//processes[d].next = &processes[i];    
//break;     
//}  
//if(d == 0) d=10;  
//if(d == (i+1)) break;   
//}   
//y=i;  
//break;  
//
//} 
//} 
//return &processes[y];     
//}    
//
//void process_init(){
//
////oo.stack = kzalloc(1);
////oo.esp = (uint32_t)(oo.stack + 4096);
////oo.ebp = oo.esp;
////oo.eip = (uint32_t)shell;
////oo.page_directory = 0;
////oo.avl = 1;
////oo.skip= 1;
////oo.next = 0;
//
//
//memset(processes, 0, sizeof(processes));
//
//struct process* pr=create_process(&shell, "filename", 0x800000);   
////struct process* r=create_process(&shell, "filename", 0x3FF000);
////struct process* or=create_process(&shell, "filename", 0x3FF000);
//current_process = pr;    
//
////return pr;  
//}
//
//
//
//
//void sched(){
////asm volatile("int $1");
//
//
//
//}
//
//
//
//void save_state(struct interrupt_frame* frame){   
//    current_process->registers.ip = frame->ip;
//    current_process->registers.cs = frame->cs;
//    current_process->registers.flags = frame->flags;
//    current_process->registers.ep = frame->esp;
//    current_process->registers.ss = frame->ss;
//    current_process->registers.eax = frame->eax;
//    current_process->registers.ebp = frame->ebp;
//    current_process->registers.ebx = frame->ebx;
//    current_process->registers.ecx = frame->ecx;
//    current_process->registers.edi = frame->edi;
//    current_process->registers.edx = frame->edx;
//    current_process->registers.esi = frame->esi;
//
//}   
//
//
//
//
//
//
//
//
//void schedule(){
//
//struct process* next;   
//if(current_process->next != 0){  
//next = current_process->next;
//}   
//else{  
//next = current_process;    
//}  
////load(current_process);   
//context_switch((uint32_t)current_process, (uint32_t)next);
//current_process = next;
//}
//
////----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
////#include "../paging/paging.h"     
////
////
////struct task* current_task = 0; 
////struct task* task_tail= 0;   
////struct task* task_head = 0;  
////
////int task_init(struct task* task){  
////struct task* task = kzalloc(sizeof(struct task));  
////
////if(!task){  
////return -1;  
////}  
////
////if(task_head ==0){  
////task_head = task; 
////task_tail=task;  
////}   
////
////task_tail->next = task; 
////task->prev = task_tail; 
////task_tail = task;  
//// 
////memset(task, 0, sizeof(struct task));  
////task->page_directory = paging_new_4gb(PAGING_IS_PRESENT | PAGING_ACCESS_FROM_ALL);  
////if(!task->page_directory){ 
////return -1;  
////}   
////
//////program address where eip is executed
////task->registers.ip = 0x400000;     
////
//////user data segment
////task->registers.ss = 0x23;   
////
//////program virtual address start
////task->registers.esp= 0x3FF000;  
////
//////user program stack size 1024 * 16 
//////program virtual address end 0x3FF000 - (1024 *16)   
////
////return 0;  
////}   





















