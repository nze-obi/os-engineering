1. heap is used for dynamic memory allocation. when your pc starts, all ram memory is uninitialized. then the bios starts to initialize parts of memory. it allocates memory to video, it allocates memory to different parts of the system that would need them. after all that, some memory is free and left uninitialized. we can use that memory for heap. we can decide to allocate 100mb, 200mb, 900mb, depending on our ram size. here we will use 100mb. starting from free memory at 0x1000000. so we are allocating 100mb(starting at address 0x1000000) to the heap. 

2. the 100mb is divided into blocks(entries) of 4096(0x1000). that is, size 4096 per block. so if you add all the blocks together, you will now get the total size of the heap(100mb). so 100mb divided by 4096 will give you the number of blocks the heap is made of. 

3. the next thing you need is the heap table. the heap table is used to track which part(blocks) of heap memory is free, taken, has next, is first, e.t.c. the heap table is also made of blocks(but each block is 1byte in size). each table block represents a heap block. so if a table block is free for example, it means that the heap block it represents is free. heap table block[0] represents heap memory block[0]. heap table block[1] represents heap memory block[1], and so on. just the way you gave free memory to heap memory(0x1000000), you also need to give free memory to heap table(to store data that tracks heap memory).   


4. whenever you need memory, from heap, the allocating function goes through the heap table to look for which parts are free. it now returns the address of free memory to you. if you want size 1567, it returns the first free one block of address. if you want 5067, it returns the first free side by side two blocks of address, and so on. whenever it returns a heap memory address to you, that area(s) in the heap table is marked as taken, so you cannot allocate memory there until you free it. when yo are done using the memory and you free it, the area(s) in heap table is marked as free so you can allocate to something else. 

5. allocating memory: void* ptr = 0x1000000;       

 
