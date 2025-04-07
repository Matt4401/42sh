/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** get built-in reference
*/

#include <string.h>

#include "builtin_commands.h"
#include "my.h"

const builtin_command_t *get_builtin_reference(const char *command)
{
    for (int i = 0; i < NB_BUILTIN_COMMANDS; i++) {
        if (my_strcmp(command, builtin_commands[i].command) == 0) {
            return &builtin_commands[i];
        }
    }
    return NULL;
}
