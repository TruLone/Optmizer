bits 16						; 16-bit code
org 0x7c00					; at sector 0

;section .text
start:
	xor ax, ax				; ax = 0
	mov ds, ax				; data segment = 0
	mov ss, ax				; stack segment = 0
	mov sp, 0x7c00			; stack grows downwards from bootloader
	
	mov ax, 0xB800			; segment address of text video memory
	mov es, ax				; load into extra segment (ES)
	mov ah, 0x0F
	
	mov si, wait_string		; Load the string into memory
	
	jmp start_string

start_string:
	lodsb					; load next byte from DS:SI into AL, increments SI
	or al, al				; check if we reached the null-terminator (0)
	jz start_done			; if end of string, wait for input

	mov ah, 0x0E			; BIOS teletype output function
	int 0x10				; BIOS video interrupt
	
	jmp start_string		; continue string writing

start_done:
	mov ah, 0x00			; press any key to continue...
	int 0x16				; BIOS wait for keystroke interrupt

	xor di, di				; video pointer (DI) = 0 (top-left corner)
	mov ah, 0x01			; start with blue text on black background
	mov bx, di_start		; move video pointer forward by the value in BX

fill_loop:
	mov si, string			; reset string pointer to the beginning for each character slot
	
char_loop:
	lodsb					; load next byte from DS:SI into AL, increments SI
	or al, al				; check if we reached the null-terminator (0)
	jz fill_loop			; if end of string, loop back to start of string
	
	mov [es:di], ax			; write character (AL) + attribute (AH) to video memory
	
	add di, bx				; advance string pointer
	
	cmp di, 4000			; if we are not done with the screen...
	jl char_loop			; continue the loop, otherwise

	inc ah					; increment the color attribute
	
	cmp ah, 0xFF			; check if it reached limit
	jne skip_color_reset
	mov ah, 0x01			; reset text color back to beginning
	
	loop char_loop			; decrement cx and repeat until the screen is full

skip_color_reset:
	add bx, di_increment	; increase step size
	cmp bx, di_limit		; reset step size if it skips too much
	jne clear_screen
	mov bx, di_start		; loop step size back to beginning
	
clear_screen:
	;commenting this entire thing out causes new iterations to layer on top of existing ones which is cool

 	;push ax				; save current character/color
	;push cx				; save counter
	;xor di, di				; start at 0
	;mov cx, 2000			; 2000 cells
	;mov ax, 0x0720			; space character (0x20) with standard grey attribute (0x07)
	;rep stosw				; fill screen with spaces
	;pop cx					; restore counter
	;pop ax					; restore character/color
	;xor di, di				; reset di to 0 for the next generation
	
	jmp char_loop			; continue printing

; if the spacing isn't a multiple of 2 it produces weird artifacts which is interesting!

di_start equ 2				; spacing start value
di_increment equ 2			; spacing increment step
di_limit equ 12				; reset spacing if above this value

wait_string db 'Looks like you can no longer boot into Windows normally, as your boot sector was Optmized煙霧!', 13, 10, 13, 10, 'Press any key to continue . . . ', 0	; the message
string db 'This system has been Optmized煙霧', 0	; the message

times 510 - ($-$$) db 0x80	; pad until byte 511 and 512
dw 0xaa55 					; fill those with boot sector signature
