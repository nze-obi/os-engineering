section .asm  
[bits 32]

;global context_switch
;global new   
;global save  
;global load   
;
;
;save:  
;mov eax, [esp + 4]  
;mov [eax], esp  
;mov [eax + 4], ebp  
;ret   
;
;load:  
;mov eax, [esp + 4]  
;mov esp, [eax + 28]  
;;mov ebp, [eax + 4]   
;ret   
;
;
;
;context_switch:
;;get parameters from stack
;mov eax, [esp + 4]
;mov ebx, [esp + 8]
;
;
; 
;
;;jmp [eax+8]  
;
;;save current state
;mov [eax], esp
;mov [eax + 4], ebp
;
;
;;push next state
;mov esp, [ebx]
;mov ebp, [ebx + 4]
;
;;jmp [ebx+8]    
;ret
;
;
;new:  
;mov ebp, esp  
;
;mov ebx, [ebp+4]  
;
;push dword [ebx+44]  
;push dword [ebx+40]  
;
;pushf 
;
;pop eax  
;or eax, 0x200  
;push eax  
;
;push dword [ebx+32]  
;push dword [ebx+28]  
;
;mov ax, [ebx+44]  
;mov ds, ax  
;mov es, ax  
;mov fs, ax  
;mov gs, ax   
;
;
;
;
;iretd  













