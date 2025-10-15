 # labwork.S
  # Written 2015-2017 by F Lundevall
  # Skeleton file for IS1200/IS1500 lab 1.
  # The macros PUSH and POP are in the public domain.
  # Please add your own code at the end of the file.

  #
  # Please keep the two macros PUSH and POP unchanged
  #
.macro	PUSH reg
	addi	$sp,$sp,-4
	sw	\reg,0($sp)
.endm

.macro	POP reg
	lw	\reg,0($sp)
	addi	$sp,$sp,4
.endm
  #
  # Please add your own code below this line
  #
  
    
	.data
	.align 2
mytime:	.word 0x5957
timstr:	.ascii "text more text lots of text\0"
	.text
	
.global time2string
.global delay
	

hexasc:
	addi $t0, $0, 10 	#condition för loop1
	add $t1, $0, 0x3a	# ASCII för nummer 0-9 
	
	addi $t3, $0, 16 	#condition för loop2
	add $t4, $0, 0x47	# ASCII för bosktäver A-F 
loop1:
	addi $t0, $t0, -1
	addi $t1, $t1, -1
	slt $t2, $a0,$t0	# 1 om a0<t0, annars 0
	bne $t2,$0,loop1	# Hoppa till loop1 om a0<t0 annars fortsätt, t2 = 0, om a0=t0 elr a0 är större
	nop
	# Om vi har kommit hit är a0=t0 eller större
	bne $a0, $t0, loop2
	nop
	# Om vi har kommit hit är a0=t0
	move $v0, $t1
	jr $ra
	
loop2:
	addi $t3, $t3, -1
	addi $t4, $t4, -1
	slt $t2, $a0,$t3	# 1 om a0<t0, annars 0
	bne $t2,$0,loop2	# Hoppa till loop2 om a0<t0 annars fortsätt, t2 = 0, om vi a0=t0 elr a0 är större
	nop
	# Om vi har kommit hit är a0=t0
	move $v0, $t4
	jr $ra

delay:
	PUSH $s1;
	PUSH $s2;
	PUSH $s3;

	j while
	nop
	
for:
	slt $s3, $s1, $s2	# Om s1=i < s2=4711 -> s3=1, annars s3=0
	addi $s1, $s1, 1	# i = i +  1
	bne $s3, $0, for	# Om s3 != 0 då hoppa till for.
	nop
	
while:
	addi $s1, $0, 0		# s1 = i
	addi $s2, $0, 2000		# for loop condition = i < 4711, s2 = 4711.
	slt $s3, $0, $a0	# Om 0 < a0=ms -> s3=1, annars s3=0
	addi $a0, $a0, -1	# ms = ms -  1
	bne $s3, $0, for	# Om s3 != 0 då hoppa till for.
	nop
	
	POP $s3;
	POP $s2;
	POP $s1;
	
	jr $ra
	nop

time2string:
	
	PUSH $ra;
	PUSH $s0;
	PUSH $s1;
	PUSH $s2;
	PUSH $s3;
	PUSH $s4;
	PUSH $s5;
	PUSH $s6;
	
	move $s0, $a0		# $s0 = destination adress
	move $s1, $a1		# $s1 = time-info
	
	srl $s6, $s1, 16
	sll $s6, $s6, 16
	sub $s1, $s1, $s6	# s1 =0x00...00abcd
	
	srl $a0, $s1, 12	# s1 = 0xabcd -> a0 = 0xa
	
	addi $s2,$0, 1		# $s2 = i, the increment

loop: 
	jal hexasc		# Get the ASCII character.
	nop
	add $s3, $0, 0x00	# Används i cases 1,2,3 och 4 som temporär hållare.
	addi $s2, $s2, 1	# increment s2 som är i.
	beq $s2, 2, case1	# Om s2 = i = 2 ska vi hoppa till case1 innan vi loopar igen.
	nop
	beq $s2, 3, case2	# Om s2 = i = 3 ska vi hoppa till case2 innan vi loopar igen.
	nop
	beq $s2, 4, case3	# Om s2 = i = 4 ska vi hoppa till case3 innan vi loopar igen.
	nop
	addi $s3, $0, 0x32
	beq $v0, $s3, two
	sb $v0, 4($s0)		# Store the fifth ASCII character in the fifth byte in s0.
	add $s5, $0, 0x00
	sb $s5, 5($s0)
	lw $s5, 0($s0)
	la $s5, timstr
	 
	 POP $s6;
	 POP $s5;
	 POP $s4;
	 POP $s3;
	 POP $s2;
	 POP $s1;
	 POP $s0;
	 POP $ra;
	
	jr $ra
	nop
	
case1: # Spara v0 till s0= desinationsadressen och ändra värdet av a0 innan vi hoppar tillbaks till loop.
	sb $v0, 0($s0) 		# Store the first ASCII character in the first byte in s0.
	sll $a0, $a0, 4		# a0 = 0xa -> a0 = 0xa0
	move $s3, $a0		# a0 = s3 = 0xa0
	srl $a0, $s1, 8		# a0 = 0xab
	sub $a0, $a0, $s3	# a0 = 0xab - 0xa0 = 0x0b = 0xb
	j loop
	nop
	
case2: # Spara v0 till s0= desinationsadressen, lägg till : och ändra värdet av a0 innan vi hoppar tillbaks till loop.
	sb $v0, 1($s0)		# Store the second ASCII character in the second byte in s0.
	add $s5, $0, 0x3A	# 0x3A =  : in ASCII
	sb $s5, 2($s0)		# Store the third ASCII character in the third byte in s0.
	srl $s3, $s1, 8		# s3 = 0xab
	sll $s3, $s3, 4		# s3 = 0xab0
	srl $a0, $s1, 4		# a0 = 0xabc
	sub $a0, $a0, $s3	# a0 = 0xc
	j loop
	nop
	
case3: # Spara v0 till s0= desinationsadressen och ändra värdet av a0 innan vi hoppar tillbaks till loop.
	sb $v0, 3($s0)		# Store the fourth ASCII character in the fourth byte in s0.
	srl $s3, $s1, 4		# s3 = 0xabc
	sll $s3, $s3, 4		# s3 = 0xabc0
	sub $a0, $s1, $s3	# a0 = 0xabcd - 0xabc0 = 0xd
	j loop
	nop 
	
two:
	add $s3, $0, 0x54
	sb $s3, 4($s0)		# Store the fifth ASCII character in the fifth byte in s0.
	add $s3, $0, 0x57
	sb $s3, 5($s0)		# Store the fifth ASCII character in the fifth byte in s0.
	add $s3, $0, 0x4f
	sb $s3, 6($s0)		# Store the fifth ASCII character in the fifth byte in s0.
	add $s5, $0, 0x00
	sb $s5, 7($s0)
	
	 POP $s6;
	 POP $s5;
	 POP $s4;
	 POP $s3;
	 POP $s2;
	 POP $s1;
	 POP $s0;
	 POP $ra;
	
	jr $ra
	nop
