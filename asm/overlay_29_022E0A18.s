	.include "asm/macros.inc"
	.include "overlay_29_022E0A18.inc"

	.text

	arm_func_start ov29_022E0A18
ov29_022E0A18: ; 0x022E0A18
	stmdb sp!, {r3, lr}
	mov r0, #0
	bl AnimationDelayOrSomething
	mov r0, #0
	bl ov29_0234B1A4
	mov r0, #0
	bl ov29_022E8BFC
	mov r0, #0
	bl SetMinimapDataE447
	ldr r0, _022E0A60 ; =DUNGEON_PTR
	mov r1, #1
	ldr r0, [r0]
	add r0, r0, #0x1a000
#ifdef JAPAN
	strb r1, [r0, #0x1a9]
#else
	strb r1, [r0, #0x24d]
#endif
	bl FadeToBlack
	mov r0, #0
	bl ov29_022E9FD0
	ldmia sp!, {r3, pc}
	.align 2, 0
_022E0A60: .word DUNGEON_PTR
	arm_func_end ov29_022E0A18

	arm_func_start GetAndStoreButtonInput
GetAndStoreButtonInput: ; 0x022E0A64
	stmdb sp!, {r3, lr}
	ldr r1, _022E0B34 ; =DUNGEON_BUTTON_INPUT
	mov r0, #0
	bl GetHeldButtons
	ldr r1, _022E0B38 ; =ov29_0237C696
	mov r0, #0
	bl GetPressedButtons
	ldr r1, _022E0B3C ; =ov29_0237C698
	mov r0, #0
	bl sub_020063F4
	ldr r0, _022E0B40 ; =DUNGEON_BUTTON_INPUT
	mov r1, #0
	strh r1, [r0, #8]
	ldrh r1, [r0]
	tst r1, #2
	ldrsh r1, [r0, #0xa]
	beq _022E0AB8
	cmp r1, #0x64
	addlt r1, r1, #1
	strlth r1, [r0, #0xa]
	b _022E0ADC
_022E0AB8:
	cmp r1, #2
	blt _022E0AD0
	cmp r1, #0xc
	ldrlth r1, [r0, #8]
	orrlt r1, r1, #2
	strlth r1, [r0, #8]
_022E0AD0:
	ldr r0, _022E0B40 ; =DUNGEON_BUTTON_INPUT
	mov r1, #0
	strh r1, [r0, #0xa]
_022E0ADC:
	ldr r0, _022E0B40 ; =DUNGEON_BUTTON_INPUT
	ldrh r1, [r0]
	tst r1, #0x100
	ldrsh r1, [r0, #0xc]
	beq _022E0B00
	cmp r1, #0x64
	addlt r1, r1, #1
	strlth r1, [r0, #0xc]
	b _022E0B24
_022E0B00:
	cmp r1, #2
	blt _022E0B18
	cmp r1, #0xc
	ldrlth r1, [r0, #8]
	orrlt r1, r1, #0x100
	strlth r1, [r0, #8]
_022E0B18:
	ldr r0, _022E0B40 ; =DUNGEON_BUTTON_INPUT
	mov r1, #0
	strh r1, [r0, #0xc]
_022E0B24:
	ldr r0, _022E0B40 ; =DUNGEON_BUTTON_INPUT
	ldrh r1, [r0, #8]
	strh r1, [r0, #6]
	ldmia sp!, {r3, pc}
	.align 2, 0
_022E0B34: .word DUNGEON_BUTTON_INPUT
_022E0B38: .word ov29_0237C696
_022E0B3C: .word ov29_0237C698
_022E0B40: .word DUNGEON_BUTTON_INPUT
	arm_func_end GetAndStoreButtonInput

	arm_func_start ov29_022E0B44
ov29_022E0B44: ; 0x022E0B44
	ldr r1, _022E0B58 ; =0x000003E7
	ldr r0, _022E0B5C ; =DUNGEON_BUTTON_INPUT
	strh r1, [r0, #0xa]
	strh r1, [r0, #0xc]
	bx lr
	.align 2, 0
_022E0B58: .word 0x000003E7
_022E0B5C: .word DUNGEON_BUTTON_INPUT
	arm_func_end ov29_022E0B44

	arm_func_start ov29_022E0B60
ov29_022E0B60: ; 0x022E0B60
	stmdb sp!, {r3, lr}
	bl IsTouchScreenUseAnywhere
	cmp r0, #0
	beq _022E0C18
	ldr r0, _022E0C24 ; =ov29_0237C6A4
	bl GetReleasedStylus
	ldr r0, _022E0C28 ; =ov29_0237C6A4
	ldrb r1, [r0, #0x2c]
	cmp r1, #0
	beq _022E0B98
	ldrh r1, [r0]
	tst r1, #0x40
	moveq r1, #0
	streqb r1, [r0, #0x2c]
_022E0B98:
	ldr r0, _022E0C28 ; =ov29_0237C6A4
	mov r2, #0
	ldrh r3, [r0]
	strh r2, [r0, #0x24]
	tst r3, #0x80
	beq _022E0BD0
	ldrh r1, [r0, #0x24]
	tst r3, #0x1000
	orr r1, r1, #0x80
	strh r1, [r0, #0x24]
	str r2, [r0, #0x28]
	movne r1, #1
	strneb r1, [r0, #0x26]
	ldmia sp!, {r3, pc}
_022E0BD0:
	tst r3, #0x40
	beq _022E0C0C
	ldr r1, [r0, #0x28]
	cmp r1, #3
	bls _022E0C00
	ldrh r1, [r0, #0x24]
	tst r3, #0x1000
	orr r1, r1, #0x40
	strh r1, [r0, #0x24]
	movne r1, #1
	strneb r1, [r0, #0x26]
	ldmia sp!, {r3, pc}
_022E0C00:
	add r1, r1, #1
	str r1, [r0, #0x28]
	ldmia sp!, {r3, pc}
_022E0C0C:
	strb r2, [r0, #0x26]
	str r2, [r0, #0x28]
	ldmia sp!, {r3, pc}
_022E0C18:
	ldr r0, _022E0C24 ; =ov29_0237C6A4
	bl sub_02006BFC
	ldmia sp!, {r3, pc}
	.align 2, 0
_022E0C24: .word ov29_0237C6A4
_022E0C28: .word ov29_0237C6A4
	arm_func_end ov29_022E0B60
