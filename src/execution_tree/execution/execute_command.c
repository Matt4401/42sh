/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** execute command
*/

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "builtin_commands.h"
#include "execution_tree.h"


int execute_command(const command_info_t *command_info, char **command,
    char **env_array, const shell_context_t *shell_context)
{
    const builtin_command_t *builtin_ref;

    if (command_info->command_type == BUILTIN) {
        builtin_ref = get_builtin_reference(command[0]);
        exit(builtin_ref->associated_function(command, get_nb_args(command),
            shell_context->env, shell_context->history));
    }
    execve(command_info->binary_path, command, env_array);
    print_execve_error(command[0]);
    exit(EXIT_FAILURE);
}
