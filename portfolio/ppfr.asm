;	Parallel Port File Receiver v1.01
;	(c) 2023 Stanislav Safronov

.model tiny
.code
org 100h

next_ctrl:
	xor cx, cx			; Reset data bits counter (ch) and data (cl)

next_bit:
	mov dx, 8078h		; Reset 'busy', set one in port 8078 bit 0 (Data 0)
	mov al, 01h
	out dx, al

	mov dl, 7ah			; Read port 807A bit 0 (Paper out)
	in al, dx

	and al, 01h			; Get one bit and shift it into data
	shl cl, 1
	add cl, al

	mov dl, 78h			; Set 'busy', set zero in port 8078 bit 0 (Data 0)
	mov al, 00h
	out dx, al

	test ch, ch			; Check data mode (counter is not zero)
	jnz input_data
	cmp cl, 17h			; Check exit control byte (00010111)
	je exit
	cmp cl, 2bh			; Check data control byte (00101011)
	jne next_bit
	mov ch, 08h			; Set data bits counter to 8
	jmp next_bit

input_data:
	dec ch				; Count bits
	jnz next_bit

	mov dl, cl			; Output byte
	mov ah, 02h
	int 21h

	jmp next_ctrl		; Wait next control

exit:
	mov ah, 4ch			; Exit to MS-DOS
	int 21h

end next_ctrl
