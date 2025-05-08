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
#include "my.h"
#include "globbings.h"
#include "shell_loop.h"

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

static char **get_expanded_command(const exec_tree_t *tree)
{
    char **formatted = command_into_string_array(tree->command);
    char **expanded;

    if (formatted == NULL) {
        return NULL;
    }
    expanded = substitute_globbings_in_args(formatted, true);
    if (expanded == NULL) {
        return formatted;
    }
    free(formatted);
    return expanded;
}

static int execute_final_command(char **formatted_command,
    const shell_context_t *shell_context)
{
    int ret_val;
    command_info_t *command_info = get_command_info(formatted_command[0],
        shell_context->env);

    if (!command_info)
        return EXIT_FAILURE;
    if (command_info->command_type == BUILTIN)
        ret_val = execute_builtin_in_parent(formatted_command, shell_context);
    else
        ret_val = execute_in_child(command_info, formatted_command,
            shell_context);
    free(command_info->binary_path);
    free(command_info);
    return ret_val;
}

int handle_default_execution(const exec_tree_t *tree,
    const shell_context_t *shell_context)
{
    char **formatted_command = get_expanded_command(tree);
    int ret;

    if (formatted_command == NULL)
        return EXIT_FAILURE;
    for (int i = 0; formatted_command[i]; i++) {
        if (strchr(formatted_command[i], BACKTICKS_CHAR) &&
            handle_backticks_execution(formatted_command, i, shell_context)
            == EXIT_FAILURE)
            return EXIT_FAILURE;
        if (formatted_command[i][0] == OPENING_PARENTHESIS) {
            return handle_parenthesis_execution(formatted_command, i,
                shell_context);
        }
    }
    ret = execute_final_command(formatted_command, shell_context);
    free(formatted_command);
    return ret;
}
