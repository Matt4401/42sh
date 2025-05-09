/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** multiples_set_cases
*/

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>

#include "my.h"
#include "env.h"
#include "execution_tree.h"

char *combine_set_arguments(char **command, int first_value_idx, int nb_args)
{
    char *name = NULL;
    char *value = NULL;
    char *concatened = NULL;

    if (first_value_idx >= nb_args)
        return NULL;
    if (first_value_idx + 2 < nb_args &&
        strcmp(command[first_value_idx + 1], "=") == 0) {
        name = command[first_value_idx];
        value = command[first_value_idx + 2];
        concatened = malloc(strlen(name) + strlen(value) + 2);
        if (!concatened)
            return NULL;
        sprintf(concatened, "%s=%s", name, value);
        return concatened;
    } else if (strchr(command[first_value_idx], '=') != NULL) {
        return strdup(command[first_value_idx]);
    } else {
        return strdup(command[first_value_idx]);
    }
}

static int verify_block(char **command, int i, shell_context_t *shell_context)
{
    if (!isalpha(command[i][0])) {
        my_perror("set", ": Variable name must begin with a letter.", 1);
        return EXIT_FAILURE;
    }
    add_or_update_var(shell_context->env, command[i]);
    return 0;
}

int handle_multiple_set(char **command, int nb_args,
    shell_context_t *shell_context, int i)
{
    char *concatened = NULL;

    if (i + 2 < nb_args && strcmp(command[i + 1], "=") == 0) {
        concatened = combine_set_arguments(command, i, nb_args);
        if (concatened) {
            add_or_update_var(shell_context->env, concatened);
            free(concatened);
        }
        return 2;
    }
    if (strchr(command[i], '=') != NULL)
        return verify_block(command, i, shell_context);
    if (!isalpha(command[i][0])) {
        my_perror("set", ": Variable name must begin with a letter.", 1);
        return EXIT_FAILURE;
    }
    add_or_update_var(shell_context->env, command[i]);
    return 0;
}
