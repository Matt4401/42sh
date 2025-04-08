/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** display env
*/

#include <stdio.h>
#include <stdlib.h>

#include "env.h"
#include "history.h"

int display_env(char **command, const int nb_args, const environment_t *envp,
    const history_t *history)
{
    const env_var_t *current;

    if (command == NULL || nb_args == 0 || envp == NULL || history == NULL)
        return EXIT_FAILURE;
    current = *envp->variables;
    while (current != NULL) {
        printf("%s=%s\n", current->var, current->value);
        current = current->next;
    }
    return 0;
}
