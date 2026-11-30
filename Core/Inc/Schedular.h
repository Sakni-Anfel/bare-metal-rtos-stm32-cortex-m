/*
 * Schedular.h
 *
 *  Created on: 21 oct. 2026
 *      Author: asus
 */

#ifndef CORE_SCHEDULAR_H_
#define CORE_SCHEDULAR_H_
#include "TCB.h"
#include "scb.h"
#include "systick.h"
#include <stdint.h>
uint32_t first_task(void);
void shcedular(void);
uint32_t next_task(void);

#endif /* CORE_SCHEDULAR_H_ */
