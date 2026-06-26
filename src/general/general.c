#include <stdint.h>  
#include <stddef.h> 
#include <stdbool.h>  


void* memset(void* ptr, int c, size_t size){ 
char* c_ptr = (char*) ptr; 
for(int i=0; i<size; i++){ 
c_ptr[i] = (char) c; 
} 
return ptr; 
}  


int memcmp(void* s1, void* s2, int count){   
char* c1 = s1; 
char* c2 = s2; 
while(count-- > 0){ 
if(*c1++ != *c2++){ 
return c1[-1] < c2[-1] ? -1 : 1; 
} 
} 
return 0;  
}  
  


int strlen(const char* ptr){ 
int i = 0; 
while(*ptr != 0){ 
i++; 
ptr += 1;  
} 
return i;  
}  



int strnlen(const char* ptr, int max){
int i = 0;
for(int i=0; i< max; i++){
if(ptr[i] == 0){ 
break; 
}  
}  
return i; 
}  



bool isdigit(char c){  
return c >= 48 && c <= 57;  
}  


int tonumericdigit(char c){  
return c - 48; 
}  


void* memcpy(void* dest, void* src, int count) {
    char* d = dest;
    char* s = src;
    
    while(count-- > 0) {
        *d++ = *s++;
    }
    
    return dest;
}

int track = 0;  
int line= 160;    
void print(char *text){   
int text_len = strlen(text);   
volatile char* video = (char*)0xB8000;
for(int i = 0; i< text_len; i++){   
video[track]=text[i];
track++;  
line--;   
video[track] = 0x02;
track++;  
line--;   
if(line == 0) line=160;  
}  
track += line;    
line = 160;  
}   




void display_init(){   
volatile char* vide = (char*)0xB8000;
int p=0;
while(p<=3180){
vide[p] = ' ';
p++;
vide[p] = 0x02;
p++;
}
}    









  
