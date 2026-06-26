#include <stdint.h>  
#include <stddef.h> 
#include "../general/general.h"   


#define HEAP_BLOCK_TABLE_ENTRY_TAKEN 0x01  
#define HEAP_BLOCK_TABLE_ENTRY_FREE 0x00 

#define HEAP_BLOCK_HAS_NEXT 0b10000000  
#define HEAP_BLOCK_IS_FIRST 0b01000000  

typedef unsigned char HEAP_BLOCK_TABLE_ENTRY;   

struct heap_table{ 
HEAP_BLOCK_TABLE_ENTRY* entries; 
size_t total; 
};  

struct heap{ 
struct heap_table* table; 
void* saddr;  
};  

struct heap kernel_heap;   
struct heap_table kernel_heap_table;  


int heap_create(struct heap* heap, void* ptr, void* end, struct heap_table* table){
int res=0;  

memset(heap, 0, sizeof(struct heap));  
heap->saddr = ptr;  
heap->table = table;  

size_t table_size = sizeof(HEAP_BLOCK_TABLE_ENTRY) * table->total;  
memset(table->entries, HEAP_BLOCK_TABLE_ENTRY_FREE, table_size);  

return 0;
}




void kheap_init(){  
int total_table_entries = 104857600 / 4096;      
kernel_heap_table.entries = (HEAP_BLOCK_TABLE_ENTRY*)(0x00007E00);  
kernel_heap_table.total = total_table_entries;   

void* end = (void*)(0x01000000 + 104857600);  
int res = heap_create(&kernel_heap, (void*)(0x01000000), end, &kernel_heap_table);  
if(res < 0){ 

} 
 
}  

//get the size you request for aligned to 4096
static uint32_t heap_align_value_to_upper(uint32_t val){ 
if((val % 4096) == 0){ 
return val;   
} 
val = (val - (val % 4096)); 
val += 4096;  
return val; 
} 

//to get if the entry is taken or free
static int heap_get_entry_type(HEAP_BLOCK_TABLE_ENTRY entry){ 
return entry & 0x0f; 
}   



//to get the start heap table entry number of the first available block you need.   so if entries 20 and 21 are available for use. it returns 20, so you can use 20 to calculate the absolute address of the heap.  
int heap_get_start_block(struct heap* heap, uint32_t total_blocks){ 
struct heap_table* table = heap->table; 
int bc = 0; 
int bs = -1; 

for(size_t i =0; i< table->total; i++){ 
if(heap_get_entry_type(table->entries[i] != HEAP_BLOCK_TABLE_ENTRY_FREE)){ 
bc = 0; 
bs = -1; 
continue; 
} 

if(bs == -1){ 
bs = i; 
} 
bc++; 
if(bc == total_blocks){ 
break; 
} 
} 
if(bs == -1){ 
return -3;    
} 
return bs; 
} 

void* heap_block_to_address(struct heap* heap, int block){ 
return heap->saddr + (block * 4096); 
}  

void heap_mark_blocks_taken(struct heap* heap, int start_block, int total_blocks){ 
int end_block = (start_block + total_blocks)- 1; 

HEAP_BLOCK_TABLE_ENTRY entry = HEAP_BLOCK_TABLE_ENTRY_TAKEN | HEAP_BLOCK_IS_FIRST;  
if(total_blocks > 1){ 
entry |= HEAP_BLOCK_HAS_NEXT;  
}  

for(int i= start_block; i<= end_block; i++){ 
heap->table->entries[i] = entry; 
entry = HEAP_BLOCK_TABLE_ENTRY_TAKEN;  
if(i != end_block - 1){ 
entry |= HEAP_BLOCK_HAS_NEXT; 
}
} 
}  

   

  
//to get the address on heap. returns the address to you.  
void* heap_malloc_blocks(struct heap* heap, uint32_t total_blocks){ 
void* address = 0; 
int start_block = heap_get_start_block(heap, total_blocks); 
if(start_block < 0){ 
goto out; 
} 

address = heap_block_to_address(heap, start_block); 

heap_mark_blocks_taken(heap, start_block, total_blocks);  

out: 
return address;  
}  

void heap_mark_blocks_free(struct heap* heap, int starting_block){ 
struct heap_table* table = heap->table; 

for(int i=starting_block; i< (int)table->total; i++){ 
HEAP_BLOCK_TABLE_ENTRY entry = table->entries[i]; 
table->entries[i] = HEAP_BLOCK_TABLE_ENTRY_FREE; 
if(!(entry & HEAP_BLOCK_HAS_NEXT)){ 
break; 
} 
} 
} 

int heap_address_to_block(struct heap* heap, void* address){ 
return ((int)(address - heap->saddr)) / 4096;  
}  
 


void* heap_malloc(struct heap* heap, size_t size){ 
size_t aligned_size = heap_align_value_to_upper(size); 
uint32_t total_blocks = aligned_size / 4096; 
return heap_malloc_blocks(heap, total_blocks); 
} 

void heap_free(struct heap* heap, void* ptr){ 
heap_mark_blocks_free(heap, heap_address_to_block(heap, ptr)); 
} 

void* kmalloc(size_t size){ 
return heap_malloc(&kernel_heap, size); 
}  


void* kzalloc(size_t size){ 
void* ptr = kmalloc(size);  
if(!ptr){ 
return 0;
}   
memset(ptr, 0x00, size);  
return ptr;   
}  



void kfree(void* ptr){ 
heap_free(&kernel_heap, ptr); 
} 

  



