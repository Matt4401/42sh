/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** locals_variables
*/

#ifndef LOCALS_VARIABLES_H_
    #define LOCALS_VARIABLES_H_

    #include "env.h"

typedef struct local_variable {
    char *name;
    char *value;
    struct local_variable *next;
} local_variable_t;

void free_locals_variables(local_variable_t *local_var);
void add_intern_var(local_variable_t **head,
    const char *name, const char *value);
local_variable_t *create_var(const char *name, const char *value);
local_variable_t *init_internal_variables(void);

#endif /* !LOCALS_VARIABLES_H_ */
