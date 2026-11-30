/*
 * task.c
 *
 *  Created on: 7 août 2026
 *      Author: asus
 */


#include"TCB.h"
uint32_t task_count =0;
  uint32_t current=0;
 typdef_TCB_parametre tasks_number[max_count];

int32_t task_create (taskfunction_t task ,
					const char * const name,
					uint8_t priority,
					uint16_t stacksize,
					uint8_t *stack_start,
					void * parametre )
{
	if((task_count>=max_count )|| (stacksize < 64) ){
		return -1;
	}
		uint32_t alignement= (uint32_t) (stack_start + stacksize );
		alignement &=~(7U<<0);
		uint32_t * sp = (uint32_t *)alignement;
	if ((alignement-(uint32_t)stack_start < 64)){ return -1;}
	sp -=16;
	for (int i =0;i < 16; i++  ){
		sp[i]=0;
	}
	sp[15] |= (1U<<24);
	sp[14]=(uint32_t) task;
	sp[14] &=~(1U<<0);
	sp[8]=(uint32_t) parametre;
	uint32_t save_task_count = task_count;

	tasks_number[save_task_count].stackpointer=sp;
	tasks_number[save_task_count].taskpriority=priority;
	tasks_number[save_task_count].stackstart=stack_start;
	tasks_number[save_task_count].stack_size=stacksize;
	tasks_number[save_task_count].stack_end=(uint8_t *) alignement;
	uint32_t i = 0;
	while ((i < task_size - 1) && (name[i] != '\0')) {
	    tasks_number[save_task_count].nametask[i] = name[i];
	    i++;
	}
	tasks_number[save_task_count].nametask[i] = '\0';
	task_count ++;
	return (int32_t ) save_task_count;
}
