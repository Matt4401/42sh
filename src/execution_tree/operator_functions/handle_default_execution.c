/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** handle_default_execution
*/

#include <builtin_commands.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "execution_tree.h"
#include "globbings.h"
#include "my.h"

static int execute_in_child(const command_info_t *command_info, char **command,
    const shell_context_t *shell_context)
{
    char **env_array = get_env_as_array(shell_context->env);
    const pid_t pid = fork();
    int status;

    if (pid == -1)
        return EXIT_FAILURE;
    if (pid == 0) {
        execute_command(command_info, command, env_array, shell_context);
        return EXIT_FAILURE;
    }
    free_double_ptr((void **) env_array);
    waitpid(pid, &status, 0);
    handle_child_signal(status);
    return get_exit_status(status);
}

static int execute_builtin_in_parent(char **command,
    const shell_context_t *shell_context)
{
    const builtin_command_t *builtin_ref = get_builtin_reference(command[0]);

    if (builtin_ref == NULL)
        return EXIT_FAILURE;
    return builtin_ref->associated_function(command, get_nb_args(command),
        shell_context->env, shell_context->history);
}

int handle_default_execution(const exec_tree_t *tree,
    const shell_context_t *shell_context)
{
    char **expanded_cmd = substitute_globbings_in_args(tree->command, true);
    command_info_t *command_info;
    int return_value;

    if (expanded_cmd == NULL)
        return EXIT_FAILURE;
    command_info = get_command_info(expanded_cmd[0], shell_context->env);
    if (command_info == NULL)
        return EXIT_FAILURE;
    if (command_info->command_type == BUILTIN) {
        return_value = execute_builtin_in_parent(expanded_cmd, shell_context);
    } else {
        return_value =
            execute_in_child(command_info, expanded_cmd, shell_context);
    }
    free(command_info->binary_path);
    free(command_info);
    return return_value;
}
