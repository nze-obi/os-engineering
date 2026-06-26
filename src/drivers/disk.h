#ifndef DISK_H  
#define DISK_H  

#include "../general/general.h"
void* kzalloc(size_t size);
void kfree(void* ptr);

//represents the disk you want to read from(usb, hard disk, and so on. e.t.c)
typedef unsigned int PEACHOS_DISK_TYPE;

//represents the hard disk
#define PEACHOS_DISK_TYPE_REAL 0

//the disk reading structure
struct disk{
PEACHOS_DISK_TYPE type;
int sector_size;
};

void disk_search_and_init();  
struct disk* disk_get(int index); 
int disk_read_block(struct disk* idisk, unsigned int lba, int total, void* buf); 
struct disk_stream{  
int pos; 
struct disk* disk;  
};  

struct disk_stream* diskstreamer_new(int disk_id); 
int diskstreamer_seek(struct disk_stream* stream, int pos);  
int diskstreamer_read(struct disk_stream* stream, void* out, int total); 
void diskstreamer_close(struct disk_stream* stream); 

int disk_read_sector(int lba, int total, void* buf);   

#endif   



