;-------------------------------------------------------
;  METHOD2.ASM
;  Main inserted part (Main Handler) of buffer overflow protection
;  by obstacle to execution of dynamic libraries functions from 
;  data and stack memory
;
;  This code should be adjusted individually for
;  every patched DLL
;
;  compile:
;     tasm method2.asm
;  link:
;     tlink method2.obj, method2.dmp /t /3
;
;
;  (C) 1999, Andrey Kolishchak 
;  
;
;-------------------------------------------------------

; Defines 

AdjustRVA1       equ     010000000h
AdjustRVA2       equ     010000000h  

; ---------------------------------------------------
;
; For each pathced vulnerable function is created
; following instructions:
;
;     push   Original_RVA
;     jmp    Main_Handler
;
; Original_RVA - RVA of patched function
; Main_Handler - handler that release protection
;


; ---------------------------------------------------

.386
_main            segment para public 'CODE' use32
                 assume cs:_main

; ---------------------------------------------------
Main_Handler:

                 pushad
; ---------------------------------------------------
;
;   now stack has folowing structure:
; 
;
;      | .  .  . |
;      |_________|
;      |   RA    |
;      |_________| esp+24h
;      |Original |
;      |func RVA |
;      |_________| esp+20h
;      |         |
;      | pushad  |
;      |         |
;      |_________| esp
;      | .  .  . |
;
; ---------------------------------------------------
                 ; get base virtual address into eax
                 call    $+5
 ;AdjustRVA1: 
                 pop     eax
                 sub     eax, AdjustRVA1
                 add     [esp+20h], eax     ; adjust original function address: Base+RVA
                 mov     ebx, [esp+24h]     ; ebx = Return Address
                 add     eax, AdjustRVA2    ; adjust exception handler address
                 ; register structured exception handler
                 push    eax
                 push    dword ptr fs:[0]
                 mov     fs:[0], esp
                 ; try write to return address
                 mov     [ebx], ebx
                 ; this pass if return address in writeble memory
                 xor     eax, eax           ;
                 mov     fs:[0], eax        ; clear exception handling chain
                 hlt                        ; arise privileged instruction exception
; ---------------------------------------------------
 ;AdjustRVA2:
                 ; Structured Exception Handler (SEH)
                 ; it gets execution flow if return address isn't in writeble memory
                 mov     eax, [esp+8]       ;
                 mov     esp, eax           ; restore stack and SEH chain
                 pop     dword ptr fs:[0]   ;
                 pop     eax                ;
                 popad
                 ret                        ; go to original fucntion
; ---------------------------------------------------
_main            ends
                 end  Main_Handler 
; ---------------------------------------------------
