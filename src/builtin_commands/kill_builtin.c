/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** kill_builtin
*/

#include "builtin_commands.h"
#include <stdio.h>

int kill_builtin([[maybe_unused]] char **command,
    [[maybe_unused]] int nb_args,
    [[maybe_unused]] shell_context_t *shell_context)
{
    printf("You are not allowed to kill a process in this shell.\n");
    return 1;
}
