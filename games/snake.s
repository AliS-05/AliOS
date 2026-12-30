org 0x2000000
bits 32
global start
center equ 2000

section .data
	body times 200 dd 0
	xPos dd 40
	yPos dd 12
	curDirection db 3; 0 = W ; 1 = A  ; 2 = S  ; 3 = D
	score db 0
	prevScore db 0
	applePos dd 0
	gameOver db 0; 0 = OK 1 = GAME OVER
	gameOverMessage db "Game Over, Play Again ?", 0
	gameOverInstructions db "Press Enter To Play Again Or ESC To Return To Shell.", 0
	scoreMsg db "Score: ", 0
section .text
	

start:
	pushad
	cld
	call init_screen
	call draw_border
	call spawn_apple
	call mainLoop
.returnToShell:
	popad
	xor eax, eax
	ret
mainLoop:
	call read_input
	call update_position

	mov al, [score]
	cmp al, [prevScore]
	je .skip_apple 
	; if prevScore and score are the same then score has not been updated 
	;meaning apple has not been collected so no need to draw a new one

	mov [prevScore], al
.skip_apple:

	call draw_player
	call draw_apple
	call draw_score
	call collisions
	call delay
	jmp mainLoop

read_input:
	in al, 0x64 ;reading keyboard status
	test al, 1 ;no key pressed
	jz .done

	in al, 0x60

	test al, 0x80 ;ignoring key releases
	jnz .done

	cmp al, 0x11 ;W
	je .up

	cmp al, 0x1F ;S
	je .down

	cmp al, 0x1E ;A
	je .left

	cmp al, 0x20 ;D
	je .right

	cmp al, 0x1C ;return
	je .enter

	cmp al, 0x01 ;escape
	je .esc

	jmp .done
.up:
	mov byte [curDirection], 0 ;up
	jmp .done

.down:
	mov byte [curDirection], 2 ;down
	jmp .done

.left:
	mov byte [curDirection], 1 ;left
	jmp .done

.right:
	mov byte [curDirection], 3 ;right
	jmp .done

.enter:
	cmp byte [gameOver], 0 ;ignore if not 1 / set
	je .done
	mov byte [gameOver], 0
	jmp .done
.esc:
	mov eax, 0 ; return code 0 = success, however returning to shell lowkey just reboots the system 
	jmp start.returnToShell
.done:
	ret	
delay:
	mov ecx, 10000000 ;this seems to be a good enough framerate / speed
	;mov ecx, 1
.loop:
	dec ecx
	jnz .loop
	ret

update_position:

	movzx ecx, byte [score]
	test ecx, ecx
	jz .save_head
	jz .move_head ; score = 0


.shift_loop:
	;each segment is 8 bytes
	; need to move body[n-1] into body[n]
	mov eax, [body + ecx * 8 - 8] ; prev x
	mov [body + ecx * 8], eax ;current x

	mov eax, [body + ecx * 8 - 4] ; prev y
	mov [body + ecx * 8 + 4], eax ;current y

	loop .shift_loop
	
.save_head:
	mov eax, [xPos]
	mov [body], eax
	mov eax, [yPos]
	mov [body + 4], eax

.move_head:
	mov al, [curDirection]
	cmp al, 0
	je .up

	cmp al, 1
	je .left

	cmp al, 2
	je .down

	cmp al, 3
	je .right

	ret

.up:
	dec dword [yPos]
	ret

.down:
	inc dword [yPos]
	ret

.left:
	dec dword [xPos]
	ret

.right:
	inc dword [xPos]
	ret

draw_player:
	movzx ecx, byte [score]
	mov eax, [body + ecx*8 + 4] ;old tail y
	imul eax, 16
	mov ebx, [body + ecx*8] ;old tail x
	imul ebx, 8

	push 0x0000 ;bg color black
	push 0x0000 ;fg color black
	push eax
	push ebx
	push ' ' ;erase tail
	mov eax, 2
	int 0x80

	mov eax, [yPos]
	imul eax, 16 ;scale y pos by 16 for font
	mov ebx, [xPos]
	imul ebx, 8 ;scale x by 8 for font

	push 0x0000 ;bg color black
	push 0x07E0 ;green foreground
	push eax
	push ebx
	push '@' ;snake head character
	mov eax, 2
	int 0x80

	movzx ecx, byte [score]
	test ecx, ecx
	jz .done ; score = 0
	xor esi, esi

.draw_body_loop:
	push ecx
	; calculate offset formula = y * 160 + x * 2
	mov eax, [body + esi*8 + 4] ; get y of this segment
	imul eax, 16; for font
	mov ebx, [body + esi*8]; get x of this segment
	imul ebx, 8 ;for font
	
	push 0x00; black bg
	push 0x7E0 ;green fg
	push eax
	push ebx
	push '@'
	mov eax, 2
	int 0x80
	
	
	inc esi
	pop ecx
	loop .draw_body_loop
.done:
	ret

init_screen:
	xor ebx, ebx
	mov ecx, 6144 ;128 columns * 48 rows
.draw:
	mov eax, ebx
	xor edx, edx
	mov edi, 128
	div edi ;eax = row, edx = column
	imul eax, 16 ;y = row * 16
	imul edx, 8 ;x = column * 8

	push 0x0000 ;bg color black
	push 0x0000 ;fg color black
	push eax ;y
	push edx ;x
	push ' ' ;space character
	mov eax, 2
	int 0x80

	inc ebx
	loop .draw
	ret

draw_border:
	mov ecx, 96 ; loops
	mov ebx, 128 ; x
.top_border:
	push 0x0000 
	push 0xFFFF 
	push 0 ; yPos
	push ebx ; xPos
	push 0xCD ; top pipe character
	mov eax, 2
	int 0x80
	add ebx, 8 ; next character
	loop .top_border

	mov ebx, 0 ; y = row 0
	mov ecx, 48
.left_border:
	push 0x0000 
	push 0xFFFF 
	push ebx ; yPos
	push 128 ; xPos, column 16
	push 0xBA ; straight pipe character
	mov eax, 2
	int 0x80
	add ebx, 16 ; next line
	loop .left_border

	mov ebx, 0 ; y = row 0
	mov ecx, 48
.right_border:
	push 0x0000 
	push 0xFFFF 
	push ebx ; yPos
	push 896 ; xPos, column 112
	push 0xBA ; straight pipe character
	mov eax, 2
	int 0x80
	add ebx, 16 ; next line
	loop .right_border

	mov ebx, 128
	mov ecx, 96
.bottom_border:
	push 0x0000 
	push 0xFFFF 	
	push 752 ; yPos, row 47 * 16
	push ebx ; xPos
	push 0xCD ; bottom pipe character
	mov eax, 2
	int 0x80
	add ebx, 8 ; next character
	loop .bottom_border
	ret

spawn_apple:
	.getCoords:
		;simulate randomness by modding the value in rdtsc with desired range
		rdtsc
		xor edx, edx
		mov ecx, 128
		div ecx ; edx = random x (0–127)

		mov ebx, edx; save x in ebx

		; x bounds: 11–69
		cmp ebx, 17
		jl .getCoords
		cmp ebx, 111
		jg .getCoords

		rdtsc
		xor edx, edx
		mov ecx, 48
		div ecx ; edx = random y (0–47)

		mov eax, edx ; y in eax

		; y bounds: 1–23
		cmp eax, 1
		jl .getCoords
		cmp eax, 46
		jg .getCoords

		mov ecx, 1024
		mul ecx ; eax = y * 1024
		add eax, ebx ; eax = y*1024 + x

		mov [applePos], eax
		ret

draw_apple:
	mov eax, [applePos]
	xor edx, edx ; clear edx, div divides edx:eax
	mov ecx, 1024
	div ecx ; eax = y, edx = x

	imul eax, 16
	imul edx, 8

	push 0x0000 ; bg color black
	push 0xF800 ; red foreground

	push eax ; yPos
	push edx ; xPos
	push 153 ; apple character

	mov eax, 2
	int 0x80

	ret

collisions:
	; check if curPos = apple
	; check if curPos = border

	; curPos = yPos * 80 + xPos
	mov eax, [yPos]
	mov ebx, 1024
	mul ebx
	add eax, [xPos]

	cmp eax, [applePos]
	je .collision_apple

	cmp dword [xPos], 16
	jle .collision_border

	cmp dword [xPos], 112
	jae .collision_border

	cmp dword [yPos], 0
	je .collision_border

	cmp dword [yPos], 47
	je .collision_border

	ret

.collision_apple:
	call spawn_apple
	inc byte [score]
	ret

.collision_border:
	call game_over
	ret
	
print_game:
	; expects esi containing message
	; and expects edi to contain start coords / offset
	; ex. 
	; mov esi, gameOverMessage
	; mov edi, 0xB8000 + center
	cld
	mov eax, edi
	xor edx, edx
	mov ecx, 1024
	div ecx ;eax = y, edx = x
	mov edi, eax ;edi = y
	mov ebx, edx ;ebx = x

.loop:
	lodsb ;loads a byte from DS:ESI into AL
	test al, al ;check if null terminator
	jz .done
	
	push 0x00
	push 0xFFFF ;white fg
	push edi ;edi specifies start coord
	push ebx ;x
	movzx eax, al ;char
	push eax
	mov eax, 2
	int 0x80
	add ebx, 8 ;next cell 
	;mov [edi], al
	;mov byte [edi+1], 0x0F
	;add edi, 2
	jmp .loop

.done:
	ret

game_over:
	inc byte [gameOver]
	call init_screen
	mov esi, gameOverMessage
	;mov edi, 0xB8000 + center - 22
	mov edi, 384 * 1024 + 362 ;message should be centered

	call print_game

	mov esi, gameOverInstructions
	mov edi, 400 * 1024 + 278
	;mov edi, 0xB8000 + center + 106

	call print_game

.hang:	
	; calls read_input and waits for enter key to be pressed
	call read_input
	cmp byte [gameOver], 0
	jne .hang

	jmp reset_game
	ret

reset_game:
	mov dword [xPos], 40
	mov dword [yPos], 12
	mov byte [score], 0
	mov byte [prevScore], 0
	mov byte [curDirection], 3
	jmp start
	ret

draw_score:
	; print_games "Score: XX" at top-left

	mov esi, scoreMsg
	mov edi, 0
	call print_game

	; edi now points right after "Score: "
	; print_game two-digit score

	movzx eax, byte [score] ; load score (0– 255)
	xor edx, edx
	mov ecx, 10
	div ecx; eax = tens, edx = ones

	add al, '0'
	push 0x0000 ;bg color black
	push 0xFFFF ;white fg
	push edi ;y
	push ebx ;x
	push eax ;tens
	mov eax, 2
	int 0x80
	add ebx, 8

	; print_game ones
	add dl, '0'
	push 0x0000 ;bg color black
	push 0xFFFF ;white fg
	push edi ;y
	push ebx ;x
	push edx ;ones
	mov eax, 2
	int 0x80

	ret
