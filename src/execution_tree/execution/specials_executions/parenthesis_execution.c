/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** parenthesis_execution
*/

#include "execution_tree.h"
#include "my.h"

#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

static int execute_subshell_command(const char *command,
    const shell_context_t *shell_context)
{
    pid_t pid = fork();
    int status = 0;

    if (pid == -1) {
        my_perror("fork", ": the fork failed", 1);
        return EXIT_FAILURE;
    }
    if (pid == 0) {
        handle_execution(command, shell_context);
        exit(EXIT_SUCCESS);
    } else {
        waitpid(pid, &status, 0);
        return get_exit_status(status);
    }
}

int handle_parenthesis_execution(char **formatted_command, int i,
    const shell_context_t *shell_context)
{
    char *subshell_cmd = strndup(formatted_command[i] + 1,
        strlen(formatted_command[i]) - 2);
    int result = 0;

    if (!subshell_cmd) {
        free(formatted_command);
        return EXIT_FAILURE;
    }
    result = execute_subshell_command(subshell_cmd, shell_context);
    free(subshell_cmd);
    free(formatted_command);
    return result;
}
