/*
 * Schedular.c
 *
 *  Created on: 21 oct. 2026
 *      Author: asus
 */


#include "Schedular.h"


uint32_t next_task(void){

	current =current+1;
	current = current % task_count;
	return current;
}
uint32_t first_task(void){
uint32_t running_task= (uint32_t) tasks_number[current ].stackpointer;
systick_init(1 , 14);//systick_init(uint32_t tick , uint8_t priority)
return running_task +32 ;
}

void shcedular(void){
	current=0;
	 SCB_priority( SCB_EXC_PENDSV ,  15);
	 SCB_priority( SCB_EXC_SYSTICK ,  14);
	 SCB_priority( SCB_EXC_SVC ,  13);
 __asm volatile ("svc 0");
}
