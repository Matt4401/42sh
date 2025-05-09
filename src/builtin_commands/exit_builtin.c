/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** exit builtin
*/

#include <builtin_commands.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "shell_context.h"

static int get_exit_status(char **command, const int nb_args)
{
    char *endptr;
    int exit_status = 0;

    if (nb_args == 1)
        return exit_status;
    if (nb_args != 2) {
        fprintf(stderr, "%s\n", EXIT_EXPRESSION_SYNTAX_MESSAGE);
        return -1;
    }
    exit_status = (int) strtol(command[1], &endptr, 10);
    if (endptr == command[1]) {
        fprintf(stderr, "%s\n", EXIT_EXPRESSION_SYNTAX_MESSAGE);
        return -1;
    }
    if (strcmp(endptr, "\0") != 0) {
        fprintf(stderr, "%s\n", EXIT_BADLY_FORMED_NUMBER_MESSAGE);
        return -1;
    }
    return exit_status;
}

int exit_builtin(char **command, const int nb_args,
    [[maybe_unused]] shell_context_t *shell_context)
{
    const int exit_status = get_exit_status(command, nb_args);

    if (exit_status == -1)
        return EXIT_FAILURE;
    if (isatty(STDIN_FILENO))
        printf("exit\n");
    shell_context->has_exited = true;
    shell_context->last_exit_status = exit_status;
    return exit_status;
}
