section .asm    

global keyboard_handler 
global timer_handler 
global fake_handler 
global wrongmem_handler   
global no_interrupt   
global in_handler   

extern keyboard_c 
extern timer_c 
extern fake_c 
extern wrongmem_c  
extern interrupt_c  
extern in_c   

keyboard_handler: 
cli  
pushad   
call keyboard_c 
popad   
sti  
iret 

timer_handler: 
cli  
pushad   
;push esp     
;push eax   
call timer_c 
;mov dword[temp_res], eax  
;add esp, 8   
popad    
;mov eax, [temp_res]   
sti  
iret            




wrongmem_handler:
cli  
pushad   
call wrongmem_c
popad   
sti  
iret   
 

fake_handler: 
cli  
pushad   
call fake_c 
popad   
sti  
iret    




no_interrupt:  
cli
pushad
call interrupt_c
popad
sti
iret


in_handler:   
cli  
pushad  
;push esp    
;push eax   
call in_c  
;add esp, 8   
popad  
sti  
iret  

section .data   
temp_res: dd 0    



