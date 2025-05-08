/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** backticks_execution
*/

#include "execution_tree.h"

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

static void replace_new_line(int read_idx, bool *last_was_space,
    int *write_idx, char *str)
{
    if (str[read_idx] == '\n' || str[read_idx] == '\t')
        if (!*last_was_space) {
            str[(*write_idx)] = ' ';
            (*write_idx)++;
            *last_was_space = true;
        }
    if (str[read_idx] == ' ') {
        if (!*last_was_space) {
            str[(*write_idx)] = str[read_idx];
            (*write_idx)++;
            *last_was_space = true;
        }
    } else {
        str[(*write_idx)] = str[read_idx];
        (*write_idx)++;
        *last_was_space = false;
    }
}

static void format_backtick_output(char *str, int len)
{
    int read_idx = 0;
    int write_idx = 0;
    bool last_was_space = false;

    str[len] = '\0';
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
    format_backtick_output(buffer, len);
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

int handle_backticks_execution(char **formatted_command,
    int i, const shell_context_t *shell_context)
{
    char *new_arg = replace_backticks_with_output(formatted_command[i],
        shell_context);

    if (!new_arg) {
        free(formatted_command);
        return EXIT_FAILURE;
    }
    free(formatted_command[i]);
    formatted_command[i] = new_arg;
    return 0;
}
