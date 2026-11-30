
.syntax unified
.cpu cortex-m4
.thumb
.global PendSV_Handler @to make the assembly file visible for the linker
.type PendSV_Handler ,%function
.global SVC_Handler
.type SVC_Handler , %function

.thumb_func

PendSV_Handler:
	ldr r0, =0x40020018
    ldr r1, =0x00000080
    str r1, [r0]
	mrs r1,psp
	stmdb r1!, {r4-r11}
	ldr r2,=current
	ldr r2, [r2]
	ldr r3,=tasks_number
	ADD  r5,r3 , r2, lsl #6
	str R1, [r5]
	push {r4,lr}
	bl next_task
	pop { r4,lr}
	ldr r3,=tasks_number
	ADD  r7,r3 , r0, lsl #6
	LDR R12, [r7]
	ldmia r12!,{r4-r11}
	msr psp, r12
	ldr r0, =0x40020018
    ldr r1, =0x00800000
    str r1, [r0]
	bx lr
	.size PendSV_Handler, .-PendSV_Handler
.thumb_func

SVC_Handler:
	bl first_task;
	msr psp, r0;
	ldr r2, =0x3;
	msr control ,r2;
	isb;
	ldr lr , = 0xfffffffd;
	bx lr ;
	.ltorg;
	.size SVC_Handler, .-SVC_Handler
