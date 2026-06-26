
[BITS 32]
extern kernel_start     
global _start 
 
_start:  
mov ax, 0x10 
mov ds, ax
mov es, ax
mov fs, ax
mov gs, ax
mov ss, ax
mov ebp, 0x00200000
;mov ebp, 0x00500000  
mov esp, ebp

in al, 0x92
or al, 2
out 0x92, al

;remap master pic  
;mov al, 00010001b  
;out 0x20, al  
;mov al, 0x20  
;out 0x21, al  
;mov al, 00000001b     
;out 0x21, al 

;enable interrupts  
;sti  

 
call kernel_start   

jmp $


times 512 - ($ - $$) db 0   


