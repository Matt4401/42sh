/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** handle single right redirection
*/

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

#include "execution_tree.h"

static pid_t execute_output_redirected_command(const exec_tree_t *command,
    const shell_context_t *shell_context, const int output_fd)
{
    const pid_t pid = fork();

    if (pid == -1)
        return EXIT_FAILURE;
    if (pid == 0) {
        dup2(output_fd, STDOUT_FILENO);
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
        fprintf(stderr, "Ambiguous output redirect.\n");
        return false;
    }
    return true;
}

int handle_single_right_redirection(const exec_tree_t *left_child,
    const exec_tree_t *right_child, const shell_context_t *shell_context)
{
    int output_fd;
    pid_t pid;
    int status;

    if (!handle_errors(left_child, right_child))
        return EXIT_FAILURE;
    output_fd = open(right_child->command[0], O_CREAT | O_WRONLY |
        O_TRUNC, 0644);
    if (output_fd == -1)
        return EXIT_FAILURE;
    pid = execute_output_redirected_command(
        left_child, shell_context, output_fd);
    close(output_fd);
    waitpid(pid, &status, 0);
    return WIFEXITED(status) ? WEXITSTATUS(status) : EXIT_FAILURE;
}
