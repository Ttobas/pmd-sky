	.include "asm/macros.inc"
	.include "overlay_29_022E0CFC.inc"

	.text

	arm_func_start ov29_022E11F8
ov29_022E11F8: ; 0x022E11F8
	stmdb sp!, {r3, r4, lr}
	sub sp, sp, #0xc
	ldr r1, _022E12EC ; =0x00000409
	add r2, sp, #4
	mov r0, #4
	mov r3, #0
	bl DirectoryFileMngr_OpenDirectoryFile
	ldr r1, [sp, #4]
	add r0, sp, #0
	bl HandleSir0Translation
	ldr lr, [sp]
	mov r4, #0
	ldr ip, _022E12F0 ; =ov29_0237C6D4
	b _022E1254
_022E1230:
	ldr r0, [lr, #8]
	add r2, ip, r4, lsl #2
	add r3, r0, r4, lsl #2
	mov r1, #4
_022E1240:
	ldrb r0, [r3], #1
	subs r1, r1, #1
	strb r0, [r2], #1
	bne _022E1240
	add r4, r4, #1
_022E1254:
	ldr r0, [lr, #0xc]
	cmp r4, r0
	blt _022E1230
	ldr r1, [lr, #4]
	mov r0, #0x120
	mul r4, r1, r0
	bl IsCurrentTilesetBackground
	cmp r0, #0
	bne _022E1298
	mov r0, #0x5000
	mov r1, #1
	mov r2, #0
	bl GetBgRegionArea
	ldr r1, [sp]
	mov r2, r4
	ldr r1, [r1]
	bl Memcpy32
_022E1298:
	mov r1, #0
	mov r2, r1
	mov r0, #0x5e00
	bl GetBgRegionArea
	mov r1, #0
	mov r2, #0x20
	bl Memset32
	mov r1, #0
	ldr r0, _022E12F4 ; =0x00005E20
	mov r2, r1
	bl GetBgRegionArea
	ldr r1, [sp]
	mov r2, #0x240
	ldr r1, [r1]
	add r1, r1, #0xc20
	add r1, r1, #0x1000
	bl Memcpy32
	add r0, sp, #4
	bl UnloadFile
	add sp, sp, #0xc
	ldmia sp!, {r3, r4, pc}
	.align 2, 0
#ifdef JAPAN
_022E12EC: .word 0x000003FD
#else
_022E12EC: .word 0x00000409
#endif
_022E12F0: .word ov29_0237C6D4
_022E12F4: .word 0x00005E20
	arm_func_end ov29_022E11F8

	arm_func_start ov29_022E12F8
ov29_022E12F8: ; 0x022E12F8
	ldr ip, _022E1300 ; =ov29_022E11F8
	bx ip
	.align 2, 0
_022E1300: .word ov29_022E11F8
	arm_func_end ov29_022E12F8

	arm_func_start ov29_022E1304
ov29_022E1304: ; 0x022E1304
	stmdb sp!, {r4, r5, r6, r7, r8, sb, sl, fp, lr}
	sub sp, sp, #0x24
	bl ResetDungeonColorPalette
	ldr r1, _022E14EC ; =0x000003FE
	add r2, sp, #8
	mov r0, #4
	mov r3, #0
	bl DirectoryFileMngr_OpenDirectoryFile
	ldr r1, [sp, #8]
	add r0, sp, #0x10
	bl HandleSir0Translation
	ldr sb, [sp, #0x10]
	ldr r4, _022E14F0 ; =OBJ_GRAPHICS_CONTROLS_PTR
	mov r8, #0
	mov r7, #0xd0
	mov r6, #0xff
	add r5, sp, #0x14
	mov fp, #1
_022E134C:
	str r7, [sp]
	str r6, [sp, #4]
	ldr r1, [sb, #8]
	mov r0, r5
	mov r2, fp
	mov r3, #0x10
	add r1, r1, r8, lsl #6
	bl FillPaletteInitInfo
	mov r1, r8, lsl #0x10
	mov r2, r1, lsr #0x10
	ldr r0, [r4]
	mov r1, r5
	bl LoadObjPalette
	add r8, r8, #1
	cmp r8, #0x10
	blt _022E134C
	ldr r4, [sp, #0x10]
	mov r0, #0x110
	mov r1, #0
	bl OamTileNumberToVramAddressOv29
	ldmia r4, {r1, r2}
	mov r2, r2, lsl #8
	mov r3, #0xd
	bl CopyAndInterleaveWrapper
	add r0, sp, #8
	bl UnloadFile
	bl ov29_022E11F8
	mov r5, #0
	ldr r2, _022E14F4 ; =ov10_022C4D54
	ldr fp, _022E14F8 ; =DUNGEON_PTR
	ldr r8, _022E14FC ; =0x00011EC8
	mov r6, #0x280
	mov r3, r5
	mov sb, #0x12
_022E13D4:
	mul r7, r5, sb
	mov r0, r5, lsl #1
	ldrsh r1, [r2, r0]
	mov r4, r3
_022E13E4:
	ldr ip, [fp]
	orr r0, r6, r1, lsl #12
	add ip, r7, ip
	add ip, ip, r4, lsl #1
	add r4, r4, #1
	strh r0, [ip, r8]
	cmp r4, #9
	add r6, r6, #1
	blt _022E13E4
	add r5, r5, #1
	cmp r5, #0x22
	blt _022E13D4
	orr r0, r6, #0xf000
	mov r0, r0, lsl #0x10
	mov r3, r0, lsr #0x10
	ldr r1, _022E14F8 ; =DUNGEON_PTR
	ldr r0, _022E1500 ; =0x00012A92
	mov r4, #0
_022E142C:
	ldr r2, [r1]
	add r2, r2, r4, lsl #1
	add r4, r4, #1
	strh r3, [r2, r0]
	cmp r4, #9
	blt _022E142C
#ifdef JAPAN
	ldr r2, _022E1504 ; =0x0000F2F0
	ldr r1, _022E14F8 ; =DUNGEON_PTR
	mov r7, #0x2f0
	mov r3, #0
_022E2AE4:
	ldr r0, [r1]
	add r0, r0, r3, lsl #1
	add r0, r0, #0x12000
	add r3, r3, #1
	strh r2, [r0, #0x88]
	cmp r3, #9
	blt _022E2AE4
	ldr r2, _022E14F4 ; =ov10_022C4D54
	ldr lr, _022E14F8 ; =DUNGEON_PTR
	add r7, r7, #1
	mov r8, #1
	mov r4, #0x1a
	mov r5, #0x19
	mov r3, #0
	mov ip, #0x12
_022E1490:
	cmp r8, #1
	moveq sl, r5
	beq _022E2B34
	cmp r8, #2
	moveq sl, r4
_022E2B34:
	mul r6, r8, ip
	mov r0, sl, lsl #1
	ldrsh r1, [r2, r0]
	mov sb, r3
_022E2B44:
	ldr fp, [lr]
	orr r0, r7, r1, lsl #12
	add fp, r6, fp
	add fp, fp, sb, lsl #1
	add fp, fp, #0x12000
	strh r0, [fp, #0x88]
	add sb, sb, #1
	cmp sb, #9
	add r7, r7, #1
	blt _022E2B44
	add r8, r8, #1
	cmp r8, #3
#else
	ldr r3, _022E1504 ; =0x0000F2F0
	ldr r1, _022E14F8 ; =DUNGEON_PTR
	ldr r0, _022E1508 ; =0x0001212C
	mov r6, #0x2f0
	mov r4, #0
_022E1458:
	ldr r2, [r1]
	add r2, r2, r4, lsl #1
	add r4, r4, #1
	strh r3, [r2, r0]
	cmp r4, #9
	blt _022E1458
	ldr r2, _022E14F4 ; =ov10_022C4D54
	ldr ip, _022E14F8 ; =DUNGEON_PTR
	ldr sb, _022E1508 ; =0x0001212C
	add r6, r6, #1
	mov r7, #1
	mov r3, #0x1a
	mov r4, #0x19
	mov fp, #0x12
_022E1490:
	cmp r7, #1
	moveq sl, r4
	beq _022E14A4
	cmp r7, #2
	moveq sl, r3
_022E14A4:
	mul r5, r7, fp
	mov r0, sl, lsl #1
	ldrsh r1, [r2, r0]
	mov r8, #0
_022E14B4:
	ldr lr, [ip]
	orr r0, r6, r1, lsl #12
	add lr, r5, lr
	add lr, lr, r8, lsl #1
	strh r0, [lr, sb]
	add r8, r8, #1
	cmp r8, #9
	add r6, r6, #1
	blt _022E14B4
	add r7, r7, #1
	cmp r7, #3
#endif
	blt _022E1490
	add sp, sp, #0x24
	ldmia sp!, {r4, r5, r6, r7, r8, sb, sl, fp, pc}
	.align 2, 0
#ifdef JAPAN
_022E14EC: .word 0x000003F2
#else
_022E14EC: .word 0x000003FE
#endif
_022E14F0: .word OBJ_GRAPHICS_CONTROLS_PTR
_022E14F4: .word ov10_022C4D54
_022E14F8: .word DUNGEON_PTR
#ifdef JAPAN
_022E14FC: .word 0x00011E24
_022E1500: .word 0x000129EE
_022E1504: .word 0x0000F2F0
#else
_022E14FC: .word 0x00011EC8
_022E1500: .word 0x00012A92
_022E1504: .word 0x0000F2F0
_022E1508: .word 0x0001212C
#endif
	arm_func_end ov29_022E1304

	arm_func_start ResetDungeonColorPalette
ResetDungeonColorPalette: ; 0x022E150C
	ldr r0, _022E154C ; =DUNGEON_PTR
	mov r3, #0
_022E1514:
	ldr r1, [r0]
	and r2, r3, #0xff
	add r1, r1, r3, lsl #2
	strb r2, [r1, #0x1e0]
	ldr r1, [r0]
	add r1, r1, r3, lsl #2
	strb r2, [r1, #0x1e1]
	ldr r1, [r0]
	add r1, r1, r3, lsl #2
	add r3, r3, #1
	strb r2, [r1, #0x1e2]
	cmp r3, #0x100
	blt _022E1514
	bx lr
	.align 2, 0
_022E154C: .word DUNGEON_PTR
	arm_func_end ResetDungeonColorPalette

	arm_func_start ov29_022E1550
ov29_022E1550: ; 0x022E1550
#ifdef JAPAN
#define OV29_022E1550_OFFSET -0xA4
#else
#define OV29_022E1550_OFFSET 0
#endif
	stmdb sp!, {r3, lr}
	bl GetFloorType
	cmp r0, #0
	bne _022E1590
	ldr r0, _022E15C4 ; =DUNGEON_PTR
	ldr r0, [r0]
	ldrb r0, [r0, #0x748]
	bl DungeonGoesUp
	cmp r0, #0
	ldr r0, _022E15C4 ; =DUNGEON_PTR
	movne r1, #0x1c
	ldr r0, [r0]
	moveq r1, #0x1b
	add r0, r0, #0x4000
	strh r1, [r0, #0xd8 + OV29_022E1550_OFFSET]
	ldmia sp!, {r3, pc}
_022E1590:
	cmp r0, #1
	ldrne r0, _022E15C4 ; =DUNGEON_PTR
	movne r1, #0x1d
	ldrne r0, [r0]
	addne r0, r0, #0x4000
	strneh r1, [r0, #0xd8 + OV29_022E1550_OFFSET]
	ldmneia sp!, {r3, pc}
	ldr r0, _022E15C4 ; =DUNGEON_PTR
	mov r1, #6
	ldr r0, [r0]
	add r0, r0, #0x4000
	strh r1, [r0, #0xd8 + OV29_022E1550_OFFSET]
	ldmia sp!, {r3, pc}
	.align 2, 0
_022E15C4: .word DUNGEON_PTR
	arm_func_end ov29_022E1550
	