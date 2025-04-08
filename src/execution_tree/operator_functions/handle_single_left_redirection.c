/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** handle single left redirection
*/

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "execution_tree.h"
#include "my.h"

pid_t execute_input_redirected_command(const exec_tree_t *command,
    const shell_context_t *shell_context, const int input_fd)
{
    const pid_t pid = fork();

    if (pid == -1)
        return EXIT_FAILURE;
    if (pid == 0) {
        dup2(input_fd, STDIN_FILENO);
        exit(execute_tree(command, shell_context));
    }
    return pid;
}

static bool handle_errors(const exec_tree_t *left_child,
    const exec_tree_t *right_child)
{
    if (right_child == NULL) {
        fprintf(stderr, "Missing name for redirect.\n");
        return false;
    }
    if (left_child == NULL) {
        fprintf(stderr, "Invalid null command.\n");
        return false;
    }
    if (right_child->operator != NULL) {
        fprintf(stderr, "Ambiguous input redirect.\n");
        return false;
    }
    return true;
}

int handle_single_left_redirection(const exec_tree_t *left_child,
    const exec_tree_t *right_child, const shell_context_t *shell_context)
{
    int input_fd;
    pid_t pid;
    int status;

    if (!handle_errors(left_child, right_child))
        return EXIT_FAILURE;
    input_fd = open(right_child->command[0], O_RDONLY);
    if (input_fd == -1) {
        my_perror(right_child->command[0], strerror(errno), true);
        return EXIT_FAILURE;
    }
    pid =
        execute_input_redirected_command(left_child, shell_context, input_fd);
    close(input_fd);
    waitpid(pid, &status, 0);
    return WIFEXITED(status) ? WEXITSTATUS(status) : EXIT_FAILURE;
}
