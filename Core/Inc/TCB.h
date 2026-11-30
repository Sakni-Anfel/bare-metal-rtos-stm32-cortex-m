/*
 * TCB.h
 *
 *  Created on: 31 juil. 2026
 *      Author: asus
 */

#ifndef CORE_INC_TCB_H_
#define CORE_INC_TCB_H_
#include <stdint.h>
#define task_size  32
#define max_count 2
extern uint32_t task_count;
extern  uint32_t current;
typedef struct {
	uint32_t *stackpointer;
	uint8_t taskpriority;
	uint8_t *stackstart;
	uint8_t *stack_end;
	uint16_t stack_size;
	char nametask[task_size];
}__attribute__((aligned(64))) typdef_TCB_parametre ;
_Static_assert (sizeof(typdef_TCB_parametre)==64,"fails");//The handler's shift depends on the size of one TCB, not on how many there are.
extern uint32_t task_count;
extern typdef_TCB_parametre  tasks_number[max_count];
extern uint32_t  current;
typedef void (*taskfunction_t)(void*);
int32_t task_create (taskfunction_t task , const char * const name, uint8_t priority, uint16_t stacksize,uint8_t *stack_start, void * parametre );
#endif /* CORE_INC_TCB_H_ */
