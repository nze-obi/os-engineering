#ifndef FF_H 
#define FF_H  


typedef struct{
uint8_t value;
}__attribute__((packed)) file_allocation_table;


typedef struct {
    uint8_t name[8];
    uint8_t ext[3];
    uint8_t attr;
    uint8_t reserved;
    uint8_t creation_time_ms;
    uint16_t creation_time;
    uint16_t creation_date;
    uint16_t access_date;
    uint16_t high_cluster;
    uint16_t mod_time;
    uint16_t mod_date;
    uint16_t start_cluster;
    uint32_t file_size;
} __attribute__((packed)) root_dir;



void fs_init();   

int create_file(char* file_name, uint8_t size);     

char* readfile_data(char* file_name);   

void writefile_data(char* file_name, char* buffer);  



#endif   




