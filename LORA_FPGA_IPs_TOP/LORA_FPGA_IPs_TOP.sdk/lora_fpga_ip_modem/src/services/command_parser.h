/*
 * command_parser.h
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#ifndef SRC_SERVICES_COMMAND_PARSER_H_
#define SRC_SERVICES_COMMAND_PARSER_H_

#include "lora_messages.h"

/* Valida el comando y los rangos admitidos antes de acceder al gatekeeper. */
int command_parser_is_valid(const lora_request_t *request);

#endif /* SRC_SERVICES_COMMAND_PARSER_H_ */
