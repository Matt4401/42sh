/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** add env var
*/


#include <stdlib.h>
#include <string.h>

#include "env.h"

static env_var_t *create_new_var(const char *var, const char *value)
{
    env_var_t *new_var = malloc(sizeof(env_var_t));

    if (new_var == NULL)
        return NULL;
    new_var->var = strdup(var);
    new_var->value = strdup(value);
    new_var->next = NULL;
    return new_var;
}

int add_env_var(environment_t *environment, const char *var,
    const char *value)
{
    env_var_t *current;

    if (environment == NULL || var == NULL || value == NULL)
        return EXIT_FAILURE;
    current = *environment->variables;
    if (current == NULL) {
        *environment->variables = create_new_var(var, value);
        environment->nb_var++;
        return EXIT_FAILURE;
    }
    while (current->next != NULL)
        current = current->next;
    current->next = create_new_var(var, value);
    environment->nb_var++;
    return 0;
}
