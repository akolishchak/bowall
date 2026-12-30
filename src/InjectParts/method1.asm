;-------------------------------------------------------
;  METHOD1.ASM
;  Main inserted part (Main Handler) of buffer overflow protection
;  by vulnerable functions monitoring
;
;  This code should be adjusted individually for
;  every patched DLL
;
;  compile:
;     tasm method1.asm
;  link:
;     tlink method1.obj, method1.dmp /t /3
;
;
;  (C) 2000, Andrey Kolishchak 
;  
;
;-------------------------------------------------------

; Defines 
 
AdjustRVA1       equ     010000000h
AdjustRVA2       equ     010000000h  
TIBExitStack     equ     0d0h
TIBExitStackSize equ     70h
TIBOffset        equ     18h
StackBase        equ     04h
StackLimit       equ     08h

; ---------------------------------------------------
;             Stored Memory Area Format
;   _____________________________________________
;  |     |       |        |     |      |         |
;  |Magic| Stack |Original|[EBP]|  EBP |  .  .  .|
;  |Value|Pointer|   RA   |Value|offest|         |
;  |_____|_______|________|_____|______|_________|
;
;  RA is Return Address
;
; ---------------------------------------------------

SaveStructSize   equ     0ch
StackPounter     equ     04h
ServiceDataSize  equ     08h
SavedEBPOffset   equ     -04h
SavedEBPValue    equ     -08h
OriginalRA       equ     -0ch
MagicValue       equ     77777777h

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
;

.386
_main            segment para public 'CODE' use32
                 assume cs:_main

Main_Handler:
                 pushad
; ---------------------------------------------------
;
;   now stack has folowing structure:
; 
;
;      | .  .  . |
;      |_________|
;      |         |
;      |Parametr1|
;      |_________| esp+28h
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
                 ; getting base virtual address into edx
                 call    $+5
 ; AdjustRVA1: 
                 pop     edx
                 sub     edx, AdjustRVA1
                 add     [esp+20h], edx       ; adjust original function: Base+RVA
                 mov     ebx, [esp+28h]       ; parametr1 into ebx
                 ; check if parametr1 placed in stack
                 cmp     ebx, fs:[StackBase]  ; parametr1 > StackBase ?
                 ja      original_call
                 cmp     ebx, fs:[StackLimit] ; parametr1 < StackLimit ?
                 jb      original_call

                 ; finding frame of parametr1
 frame_base_loop:
                 cmp     ebp, fs:[StackBase]  ; StackBase > current frame base
                 ja      short original_call
                 cmp     ebp, fs:[StackLimit] ; StackLimit < current frame base
                 jb      short original_call
                 mov     eax,[ebp+0]          ; get next frame base
                 cmp     eax, fs:[StackBase]  ; StackBase > next frame base
                 ja      short original_call
                 cmp     eax, fs:[StackLimit] ; StackLimit < next frame base
                 jb      short original_call
                 cmp     ebx, ebp             ;  parametr1 < frame base ? 
                 jb      short check_first_save
                 cmp     ebp, eax             ;  next frame base equal currect frame ? 
                 jz      short original_call
                 mov     ebp, eax             ;  get next frame
                 jmp     short frame_base_loop
 ; ---------------------------------------------------

 check_first_save:
                 ; frame base value, offset and original RA
                 ; stored in thread exit stack that isn't used until thread terminated
                 mov     eax, MagicValue
                 mov     ebx, fs:[TIBOffset]
                 add     ebx, TIBExitStack    ; 
                 cmp     eax, [ebx]           ; first position = Magic Value ?
                 jz      short save_orig_info
                 ; stored area isn't prepared
                 ; format stored area
                 mov     dword ptr [ebx], MagicValue  ; create Magic Value
                 mov     eax, ServiceDataSize
                 mov     [ebx+StackPounter], eax      ; create current Stack Pointer

 save_orig_info: 
                 ; save frame base value, offset and original RA
		 ; current stack pointer > exit stack size
                 cmp     dword ptr [ebx+StackPounter], TIBExitStackSize
                 ja      short original_call
                 mov     eax, SaveStructSize
                 add     [ebx+StackPounter], eax
                 add     ebx, [ebx+StackPounter]
                 mov     [ebx+SavedEBPOffset], ebp
                 mov     eax, [ebp+0]
                 mov     [ebx+SavedEBPValue], eax
                 mov     eax, [esp+24h]
                 mov     [ebx+OriginalRA], eax
                 ; rewrite original RA with AdjustRVA2
                 add     edx, AdjustRVA2
                 mov     [esp+24h], edx

 original_call:                         
                                        
                 popad
                 ret                 ; go to original function code

 ; ----------------------------------------------------
 ;AdjustRVA2:
                 ; we here after original function call
                 push    eax                        ; place for ret address
                 pushad
                 ; get saved frame base offest and value
                 mov     ebx, fs:[TIBOffset]
                 add     ebx, TIBExitStack
                 mov     edx, ebx
                 add     ebx, [ebx+StackPounter]
                 mov     ebp, [ebx+SavedEBPOffset]
                 mov     eax, [ebx+SavedEBPValue]
                 cmp     eax, [ebp+0]               ; saved EBP value = current value
                 jz      short ok_pass
                 hlt                                ; if no then arise 
						    ; privileged instruction exception
 ; ----------------------------------------------------
 ok_pass:                         
                 ; restore original return address
                 mov     eax, [ebx+OriginalRA]
                 mov     [esp+20h], eax
    		 ; clear save area from stored value
                 mov     eax, SaveStructSize
                 sub     [edx+StackPounter], eax    ; decrease Stack Pointer
                 popad
                 ret                                ; go to return address
 ; ----------------------------------------------------
_main            ends
                 end  Main_Handler 
; ---------------------------------------------------

