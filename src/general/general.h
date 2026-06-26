#ifndef MAIN_H 
#define MAIN_H 
#include <stddef.h>  
#include <stdbool.h>  
#define PEACHOS_ALL_OK 0
#define EIO 1
#define EINVARG 2
#define ENOMEM 3
#define EBADPATH 4
#define EFSNOTUS 5
#define ERDONLY 6
#define EUNIMP 7
#define EISTKN 8

void* memset(void* ptr, int c, size_t size);
int memcmp(void* s1, void* s2, int count);  

unsigned char insb(unsigned short port);  
unsigned short insw(unsigned short port);  

void outb(unsigned short port, unsigned char val);    
void outw(unsigned short port, unsigned short val);    

int strlen(const char* ptr);  

int strnlen(const char* ptr, int max);  


int tonumericdigit(char c);    

bool isdigit(char c);  

void* memcpy(void* dest, void* src, int count); 

void print(char *text);       
extern int track;  
extern int line;   

void display_init();  


#endif   




