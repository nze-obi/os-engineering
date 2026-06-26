section .asm 
;global enter_user_mode 
;extern user_start 
;;extern oo  
;extern processes     
;extern current_process   
;extern taskA  
;
;
;enter_user_mode: 
;
;cli
;
;mov ax, 0x23
;mov ds, ax
;mov es, ax
;mov fs, ax
;mov gs, ax
;
;
;push 0x23  ; ss (user data + rpl=3)
;
;;;push user_stack_top
;push   0x800000
;; 0xBFFFF000  ; esp (user stack top)
;
;sti  
;pushf 
;push 0x1B  
;;push dword [oo+8]    
;push user_start  
;iretd       








