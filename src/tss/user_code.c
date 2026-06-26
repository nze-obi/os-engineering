

void user_start(void){ 
volatile char* v = (char*)0xb8000; 

 
v[12] = 'U';
v[13] = 0x02;  

asm volatile("int $5"); 
while(1); 
}  
