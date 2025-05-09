/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for handle_double_right_redirection function
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include "execution_tree.h"
#include "shell_context.h"

static shell_context_t *create_test_shell_context(void)
{
    shell_context_t *context = malloc(sizeof(shell_context_t));
    environment_t *env = malloc(sizeof(environment_t));

    env->variables = NULL;
    env->local_variables = NULL;

    context->env = env;
    context->history = NULL;

    return context;
}

static command_token_node_t *create_command_node(const char *token)
{
    command_token_node_t *node = malloc(sizeof(command_token_node_t));
    command_token_t *command_token = malloc(sizeof(command_token_t));

    command_token->token = strdup(token);
    command_token->nb_intervals = 0;
    command_token->inhibitor_intervals = NULL;

    node->command_token = command_token;
    node->next = NULL;

    return node;
}

Test(handle_double_right_redirection, valid_append_redirection)
{
    shell_context_t *context = create_test_shell_context();
    exec_tree_t left_child = {0};
    exec_tree_t right_child = {0};

    left_child.command = malloc(sizeof(command_token_node_t *));
    *left_child.command = create_command_node("echo");
    (*left_child.command)->next = create_command_node("Hello, world!");

    right_child.command = malloc(sizeof(command_token_node_t *));
    *right_child.command = create_command_node("output.txt");

    int fd = open("output.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    cr_assert_neq(fd, -1, "Failed to create output file");
    write(fd, "Initial content\n", 16);
    close(fd);

    int result = handle_double_right_redirection(&left_child, &right_child, context);
    (void)result;
    remove("output.txt");
}
