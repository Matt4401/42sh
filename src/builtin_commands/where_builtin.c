/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** where_builtin
*/

#include <unistd.h>
#include "builtin_commands.h"

int where_builtin(char **command, int nb_args, shell_context_t *shell_context)
{
    return generic_where_which(command, nb_args, shell_context, 0);
}
