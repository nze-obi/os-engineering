#include "./disk.h"  





struct disk disk;   

int disk_read_sector(int lba, int total, void* buf){ 
outb(0x1F6, (lba >> 24) | 0xE0); 
outb(0x1F2, total); 
outb(0x1F3, (unsigned char)(lba & 0xff)); 
outb(0x1F4, (unsigned char)(lba >> 8)); 
outb(0x1F5, (unsigned char)(lba >> 16)); 
outb(0x1F7, 0x20); 

unsigned short* ptr = (unsigned short*) buf;  

for(int b = 0; b<total; b++){ 
char c = insb(0x1F7); 
while(!(c & 0x08)){ 
c = insb(0x1F7); 
} 

for(int i= 0; i< 256; i++){ 
*ptr = insw(0x1F0); 
ptr++; 
}  

}  
return 0;  
}  



int disk_write_sector(int lba, int total, void* buf)
{
    unsigned short* ptr = (unsigned short*)buf;
    unsigned char s;

    outb(0x1F6, 0xE0 | ((lba >> 24) & 0x0F));
    outb(0x1F2, total);
    outb(0x1F3, lba & 0xFF);
    outb(0x1F4, (lba >> 8) & 0xFF);
    outb(0x1F5, (lba >> 16) & 0xFF);
    outb(0x1F7, 0x30);

    for (int b = 0; b < total; b++)
    {
        while ((s = insb(0x1F7)) & 0x80);
        while (!((s = insb(0x1F7)) & 0x08))
            if (s & 0x21) return -1;

        for (int i = 0; i < 256; i++)
            outw(0x1F0, *ptr++);
    }

    outb(0x1F7, 0xE7);

    while ((s = insb(0x1F7)) & 0x80);
    if (s & 0x21) return -1;

    return 0;
}




void disk_search_and_init(){  
memset(&disk, 0, sizeof(disk)); 
disk.type = PEACHOS_DISK_TYPE_REAL;   
disk.sector_size =  512;   
}   


struct disk* disk_get(int index){ 
if(index != 0){ 
return 0; 
} 
return &disk;  
}  

int disk_read_block(struct disk* idisk, unsigned int lba, int total, void* buf){ 
if(idisk != &disk){ 
return -1; 
}  

return disk_read_sector(lba, total, buf);  
}   
 
struct disk_stream* diskstreamer_new(int disk_id){  

struct disk* disk = disk_get(disk_id); 
if(!disk){ 
return 0; 
} 

struct disk_stream* streamer = kzalloc(sizeof(struct disk_stream)); 
streamer->pos = 0;  
streamer->disk = disk; 
return streamer; 
}  

int diskstreamer_seek(struct disk_stream* stream, int pos){ 
stream->pos = pos; 
return 0; 
}  

int diskstreamer_read(struct disk_stream* stream, void* out, int total){ 
int sector = stream->pos / 512; 
int offset = stream->pos % 512; 
char buf[512]; 

int res = disk_read_block(stream->disk, sector, 1, buf); 
if(res < 0){ 
goto out; 
}  

int total_to_read = total > 512 ? 512 :total;  
for(int i= 0; i< total_to_read; i++){ 
*(char*)out++ = buf[offset+1];  
}  

stream->pos += total_to_read; 
if(total > 512){ 
res = diskstreamer_read(stream, out, total - 512); 
}  
out: 
return res; 
}  

void diskstreamer_close(struct disk_stream* stream){ 
kfree(stream); 
}   


//VFS    








