/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** unset
*/

#include "env.h"
#include "history.h"
#include "my.h"
#include "shell_context.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static void delete_var(local_variable_t **head, local_variable_t *var)
{
    local_variable_t *tmp = *head;
    local_variable_t *prev = NULL;

    while (tmp != NULL && tmp != var) {
        prev = tmp;
        tmp = tmp->next;
    }
    if (tmp == NULL)
        return;
    if (prev == NULL)
        *head = tmp->next;
    else
        prev->next = tmp->next;
    free(tmp->name);
    free(tmp->value);
    free(tmp);
}

static int check_unset_args(int nb_args)
{
    if (nb_args < 2) {
        fprintf(stderr, "unset: Too few arguments.\n");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

static void remove_single_variable(char *var_name, environment_t *envp)
{
    local_variable_t *tmp = envp->local_variables;

    while (tmp != NULL) {
        if (strcmp(tmp->name, var_name) == 0) {
            delete_var(&envp->local_variables, tmp);
            return;
        }
        tmp = tmp->next;
    }
}

int unset_function(char **command, int nb_args, shell_context_t *shell_context)
{
    if (!shell_context)
        return EXIT_FAILURE;
    if (check_unset_args(nb_args) == EXIT_FAILURE)
        return EXIT_FAILURE;
    for (int i = 1; i < nb_args; i++)
        remove_single_variable(command[i], shell_context->env);
    return 0;
}
