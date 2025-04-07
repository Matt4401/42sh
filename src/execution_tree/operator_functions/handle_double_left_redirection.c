/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** handle double left redirection
*/

#include <fcntl.h>
#include <my.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "execution_tree.h"

static void print_question_mark(void)
{
    if (isatty(STDIN_FILENO))
        mini_printf("? ");
}

static void handle_heredoc(int fds[2], const char *delimiter)
{
    char *input = NULL;
    size_t buffsize = 0;
    const int delimiter_len = my_strlen(delimiter);

    print_question_mark();
    getline(&input, &buffsize, stdin);
    while (my_strncmp(input, delimiter, delimiter_len) != 0) {
        print_question_mark();
        write(fds[1], input, strlen(input));
        getline(&input, &buffsize, stdin);
    }
    free(input);
}

static bool handle_errors(const exec_tree_t *left_child,
    const exec_tree_t *right_child)
{
    if (right_child == NULL) {
        my_putstr_error("Missing name for redirect.\n");
        return false;
    }
    if (left_child == NULL) {
        my_putstr_error("Invalid null command.\n");
        return false;
    }
    return true;
}

int handle_double_left_redirection(const exec_tree_t *left_child,
    const exec_tree_t *right_child, const shell_context_t *shell_context)
{
    int fds[2];
    pid_t pid;
    int status;

    if (!handle_errors(left_child, right_child))
        return EXIT_FAILURE;
    if (pipe(fds) == -1)
        return EXIT_FAILURE;
    handle_heredoc(fds, right_child->command[0]);
    close(fds[1]);
    pid = execute_input_redirected_command(left_child, shell_context, fds[0]);
    close(fds[0]);
    waitpid(pid, &status, 0);
    return WIFEXITED(status) ? WEXITSTATUS(status) : EXIT_FAILURE;
}
