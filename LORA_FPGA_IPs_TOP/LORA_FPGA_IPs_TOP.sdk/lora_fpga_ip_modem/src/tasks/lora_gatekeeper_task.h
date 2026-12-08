/*
 * lora_gatekeeper_task.h
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#ifndef SRC_TASKS_LORA_GATEKEEPER_TASK_H_
#define SRC_TASKS_LORA_GATEKEEPER_TASK_H_

/* Unico propietario del SX1278 y de los IP AXI asociados al transceptor. */
void lora_gatekeeper_task(void *parameters);

#endif /* SRC_TASKS_LORA_GATEKEEPER_TASK_H_ */
