DISK READ  
1. 0x1f6: to select master drive  
2. 0x1f2: number of sectors you want to read  
3. 0x1f3: the first sector of disk you want to read from(lba).  
4. 0x1f4: lba >> 8(bits 8 to 15)       
5. 0x1f5: lba >> 16(bits 16 to 23)   
6. 0x1f7: a. 0x20(to read) b. 0x30(to write) c. while(!(c & 0x08)){
c = insb(0x1F7);     
}  This loops, reading a byte from I/O port 0x1F7 into variable c, until bit 3 (value 0x08) of c becomes set.  

7. 0x1f0:  for(int i= 0; i< 256; i++){
*ptr = insw(0x1F0);
ptr++;
}  This reads 256 words (512 bytes) from I/O port 0x1F0 (the ATA data register) and stores them sequentially into memory starting at the address pointed to by ptr, incrementing ptr after each word.   
    
DISK WRITE  





 
