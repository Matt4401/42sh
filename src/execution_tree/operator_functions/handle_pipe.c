/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** handle pipe
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

#include "execution_tree.h"

static int execute_left_command(const exec_tree_t *left_child,
    const shell_context_t *shell_context, const int fds[2])
{
    const pid_t pid = fork();

    if (pid == 0) {
        dup2(fds[1], STDOUT_FILENO);
        close(fds[0]);
        exit(execute_tree(left_child, shell_context));
    }
    return pid;
}

static int execute_right_command(const exec_tree_t *right_child,
    const shell_context_t *shell_context, const int fds[2])
{
    const pid_t pid = fork();

    if (pid == 0) {
        dup2(fds[0], STDIN_FILENO);
        close(fds[1]);
        exit(execute_tree(right_child, shell_context));
    }
    return pid;
}

static bool handle_errors(const exec_tree_t *left_child,
    const exec_tree_t *right_child)
{
    if (left_child == NULL || right_child == NULL) {
        fprintf(stderr, "Invalid null command.\n");
        return false;
    }
    return true;
}

int handle_pipe(const exec_tree_t *left_child,
    const exec_tree_t *right_child, const shell_context_t *shell_context)
{
    int fds[2];
    pid_t left_pid;
    pid_t right_pid;
    int left_status;
    int right_status;

    if (pipe(fds) != 0)
        return EXIT_FAILURE;
    if (!handle_errors(left_child, right_child))
        return EXIT_FAILURE;
    left_pid = execute_left_command(left_child, shell_context, fds);
    right_pid = execute_right_command(right_child, shell_context, fds);
    waitpid(left_pid, &left_status, 0);
    close(fds[1]);
    waitpid(right_pid, &right_status, 0);
    close(fds[0]);
    return WIFEXITED(left_status) && WIFEXITED(right_status) ?
        WEXITSTATUS(right_status) : EXIT_FAILURE;
}
