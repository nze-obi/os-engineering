#include "../general/general.h"  
#include <stdint.h>     
#include <stddef.h>  
#include "../fs/fs.h"

int disk_read_sector(int lba, int total, void* buf);
int disk_write_sector(int lba, int total, void* buf);

//sectors per cluster = 20     
//reserved sector = 200sectors, which is 10 clusters. sectors 0 to 200             
//fat = 1 cluster  which is 80 sectors. sectors 201 - 220   
//fat entry size = 1 byte per entry   
//root directory = 1 cluster, which is 20 sectors. sectors 221 - 240     
//root directory entry size = 32 bytes per entry      
// kernel = 1 to 200   
// boot =0 
// data = cluster:sectors 250 - 1250      
// clusters per file = 1   
 
//FAT:  
//0 = free 
//1 = 1 cluster 
//2= 2 clusters
//3= 3 clusters
//... and so on   
// 8= taken   

//------------------------------------------------------------
file_allocation_table fat[10240];  
root_dir root[320];


void fs_init(){  
memset(fat, 0, sizeof(fat));
memset(root, 0, sizeof(root));
}   



int create_file(char file_name[8], uint8_t size){

disk_read_sector(201, 20, fat);

//populate file allocation table
int res=0; 
int clust = 0;
for(int i=0; i<10240; i++){
res=0;

if(fat[i].value == 0){

int c=1;
for(int j =0; j<size-1; j++){

if(fat[i+c].value != 0){
res =1;      
}   
c++;

}    

if(res ==0){
int fig = 0; 

for(int k =0; k<size; k++){
fat[i+fig].value = size-fig;
fig++; 
} 
break;
} 

} 

clust++;  
} 
disk_write_sector(201, 20, fat);


//populate root directory
if(clust < 10240){ 
disk_read_sector(221, 20, root);
for(int i=0; i<320; i++){
if(root[i].attr==0){
root[i].start_cluster = clust;
root[i].file_size = size;
memcpy(root[i].name, file_name, 8);
root[i].attr = 1;  
break;   
}
} 
}  
disk_write_sector(221, 20, root);



return clust;   
}  



char* readfile_data(char* file_name){
disk_read_sector(221, 20, root);
char* b;  

for(int i= 0; i< 320; i++){

if(memcmp(file_name, root[i].name, sizeof(file_name))== 0){
int start_sector =  250 + (root[i].start_cluster * 20);
int size = root[i].file_size * 20;
char buffer[size * 512];

disk_read_sector(start_sector, size, buffer);
b = buffer; 
break;
}  
} 

return b;
}  


void writefile_data(char* file_name, char* buffer){
disk_read_sector(221, 20, root);

for(int i= 0; i< 320; i++){

if(memcmp(file_name, root[i].name, sizeof(file_name))== 0){
int start_sector =  250 + (root[i].start_cluster * 20);
int size = root[i].file_size * 20;

disk_write_sector(start_sector, size, buffer);
break;
} 

}  

} 






