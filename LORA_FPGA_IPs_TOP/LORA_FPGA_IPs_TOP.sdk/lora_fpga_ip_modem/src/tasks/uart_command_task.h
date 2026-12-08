/*
 * uart_command_task.h
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#ifndef SRC_TASKS_UART_COMMAND_TASK_H_
#define SRC_TASKS_UART_COMMAND_TASK_H_

/* Recibe tramas UART, publica solicitudes y serializa las respuestas. */
void uart_command_task(void *parameters);

#endif /* SRC_TASKS_UART_COMMAND_TASK_H_ */
