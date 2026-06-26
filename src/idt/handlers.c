#include <stdint.h> 
#include "./idt.h"   
#include "../general/general.h"  
#include "../scheduler/process.h"  
extern int run;    
void taskB();   
//extern void outb(uint16_t port, uint8_t val);
//extern uint8_t inb(uint16_t port);
int j=640;
void taskC();  
void taskB();    
char keyboard_map[128] = {
    0,  27, '1','2','3','4','5','6','7','8','9','0','-','=', 
    '\b','\t','q','w','e','r','t','y','u','i','o','p','[',']',
    '\n', 0, 'a','s','d','f','g','h','j','k','l',';','\'','`',
    0, '\\','z','x','c','v','b','n','m',',','.','/',0,'*',
    0,' '
};

char input_buffer[128];
int input_pos = 0;
void buffer_init(){  
for(int i=0; i<128; i++){ 
input_buffer[i] = 0; 
} 
}  

int al=0; 
void keyboard_c() {
unsigned char scancode = insb(0x60);
  
if (!(scancode & 0x80)) {
    char t = keyboard_map[scancode];
if(t !='\n'){  
volatile char* video = (char*)0xB8000;
video[track]=t;
track++;
line--;
video[track] = 0x02;
track++;
line--;
if(line == 0) line=160;
}  
else{   
track += line;
line = 160;
}  
}


char c = keyboard_map[scancode];
 
input_buffer[input_pos]=c;  
if(al == 0){ 
input_pos++;  
al=1;  
} 
else{ 
al=0;  
}    


outb(0x20, 0x20); 
} 

void shell(){
volatile char* df = (char*)0xB8000;   

volatile char* video = (char*)0xB8000;

while(1){ 
df[0] = 'A';  
df[1] = 0x02;   
 
for(int i=0; i<128; i++){  
if(input_buffer[i] == '\n'){ 
char filename[128];   
for(int k=0; k<128; k++){
filename[k] = 0;
}
 
for(int a=0; a<i; a++){
filename[a] = input_buffer[a];   
}

//------------
if((memcmp(filename, "clear", 5) == 0) && (!filename[6])){ 
display_init();  
track=0; 
line=160;   
}  
else{
print(filename);  
}  
//------------

input_pos=0;
buffer_init();  

}  
}  
}  
}





void* timer_c(int cmd, struct interrupt_frame* frame){  
void* res = 0;    
volatile char* d = (char*)0xB8000;
 
static int tick = 0; 
tick++; 

if(tick % 100 ==0){   
} 

outb(0x20, 0x20); 
return res;   
} 


void wrongmem_c() {
volatile char* video = (char*)0xB8000;

//unsigned char scancode = insb(0x60);

video[20] = 'W';

video[21] = 0x02;

while(1);  
outb(0x20, 0x20);
}



void fake_c() {
volatile char* video = (char*)0xB8000;

unsigned char scancode = insb(0x60);

video[80] = 'F';
j++; 
video[81] = 0x02;
j++; 

outb(0x20, 0x20);
}

void interrupt_c(){ 
volatile char* video = (char*)0xB8000;

unsigned char scancode = insb(0x60);

video[10] = 'N';
j++;  
video[11] = 0x02;
j++;  

outb(0x20, 0x20);
}


void in_c(){  

outb(0x20, 0x20);    
}   






