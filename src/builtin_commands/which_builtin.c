/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** which_builtin
*/

#include "builtin_commands.h"

int which_builtin(char **command, int nb_args, shell_context_t *shell_context)
{
    return generic_where_which(command, nb_args, shell_context, 1);
}
