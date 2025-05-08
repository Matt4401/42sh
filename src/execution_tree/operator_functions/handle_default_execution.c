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

static void replace_new_line(int read_idx, bool *last_was_space,
    int *write_idx, char *str)
{
    if (str[read_idx] == '\n' || str[read_idx] == '\t') {
        if (!*last_was_space) {
            str[(*write_idx)++] = ' ';
            *last_was_space = true;
        }
    } else if (str[read_idx] == ' ') {
        if (!*last_was_space) {
            str[(*write_idx)++] = str[read_idx];
            *last_was_space = true;
        }
    } else {
        str[(*write_idx)++] = str[read_idx];
        *last_was_space = false;
    }
}

static void format_backtick_output(char *str)
{
    int read_idx = 0;
    int write_idx = 0;
    bool last_was_space = false;

    while (str[read_idx]) {
        replace_new_line(read_idx, &last_was_space, &write_idx, str);
        read_idx++;
    }
    str[write_idx] = '\0';
}

static bool extract_backtick_parts(const char *arg, char **before,
    char **inner, char **after)
{
    const char *start = strchr(arg, BACKTICKS_CHAR);
    const char *end = start ? strchr(start + 1, BACKTICKS_CHAR) : NULL;

    if (!start || !end)
        return false;
    *before = strndup(arg, start - arg);
    *inner = strndup(start + 1, end - start - 1);
    *after = strdup(end + 1);
    return *before && *inner && *after;
}

static char *capture_command_output(const char *command,
    const shell_context_t *shell_context, int *pipefd, int saved_stdout)
{
    char buffer[MAX_CMD_RESULT] = {0};
    size_t len = 0;

    if (pipe(pipefd) == -1)
        return NULL;
    saved_stdout = dup(STDOUT_FILENO);
    dup2(pipefd[1], STDOUT_FILENO);
    close(pipefd[1]);
    handle_execution(command, shell_context);
    fflush(stdout);
    dup2(saved_stdout, STDOUT_FILENO);
    close(saved_stdout);
    len = read(pipefd[0], buffer, sizeof(buffer) - 1);
    close(pipefd[0]);
    if (len == 0 || buffer[0] == '\0') {
        dprintf(STDERR_FILENO, ": Command not found.\n");
        return NULL;
    }
    buffer[len] = '\0';
    format_backtick_output(buffer);
    return strdup(buffer);
}

static void free_backticks_helper(char *before, char *after, char *inner)
{
    free(before);
    free(inner);
    free(after);
}

char *replace_backticks_with_output(const char *arg,
        const shell_context_t *shell_context)
{
    char *before = NULL;
    char *inner = NULL;
    char *after = NULL;
    char *output = NULL;
    char *result = NULL;
    int pipefd[2];
    int saved_stdout = 0;

    if (!extract_backtick_parts(arg, &before, &inner, &after))
        return strdup(arg);
    output =
        capture_command_output(inner, shell_context, pipefd, saved_stdout);
    if (!output) {
        free_backticks_helper(before, after, inner);
        return NULL;
    }
    asprintf(&result, "%s%s%s", before, output, after);
    free_backticks_helper(before, after, inner);
    free(output);
    return result;
}

int handle_default_execution(const exec_tree_t *tree,
    const shell_context_t *shell_context)
{
    char **formatted_command = get_expanded_command(tree);
    int ret_val;

    if (formatted_command == NULL)
        return EXIT_FAILURE;
    for (int i = 0; formatted_command[i]; i++) {
        if (strchr(formatted_command[i], BACKTICKS_CHAR)) {
            char *new_arg = replace_backticks_with_output(formatted_command[i],
                shell_context);
            if (!new_arg) {
                free(formatted_command);
                return EXIT_FAILURE;
            }
            free(formatted_command[i]);
            formatted_command[i] = new_arg;
        }
        // if (formatted_command[i][0] == OPENING_PARENTHESIS) {
        //     char *subshell_cmd = strndup(formatted_command[i] + 1, strlen(formatted_command[i]) - 2);
        //     if (!subshell_cmd) {
        //         free(formatted_command);
        //         return EXIT_FAILURE;
        //     }
        //     pid_t pid = fork();
        //     if (pid == -1) {
        //         perror("fork");
        //         free(subshell_cmd);
        //         free(formatted_command);
        //         return EXIT_FAILURE;
        //     }
        //     if (pid == 0) {
        //         handle_execution(subshell_cmd, shell_context);
        //         exit(EXIT_SUCCESS);
        //     } else {
        //         int status = 0;
        //         waitpid(pid, &status, 0);
        //         free(subshell_cmd);
        //         free(formatted_command);
        //         return get_exit_status(status);
        //     }
        // }
    }
    command_info_t *command_info = get_command_info(
        formatted_command[0], shell_context->env);
    if (command_info == NULL) {
        free(formatted_command);
        return EXIT_FAILURE;
    }
    if (command_info->command_type == BUILTIN) {
        ret_val = execute_builtin_in_parent(formatted_command, shell_context);
    } else {
        ret_val =
            execute_in_child(command_info, formatted_command, shell_context);
    }
    free(command_info->binary_path);
    free(command_info);
    free(formatted_command);
    return ret_val;
}
