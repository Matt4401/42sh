/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for handle_default_execution function
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdlib.h>
#include <string.h>
#include "execution_tree.h"
#include "shell_context.h"
#include "command_tokenizing.h"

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

static void free_command_list(command_token_node_t *head)
{
    command_token_node_t *current = head;
    command_token_node_t *next;

    while (current != NULL) {
        next = current->next;
        free(current->command_token->token);
        free(current->command_token);
        free(current);
    }
}

Test(handle_default_execution, valid_simple_command)
{
    shell_context_t *context = create_test_shell_context();
    exec_tree_t tree = {0};

    tree.command = malloc(sizeof(command_token_node_t *));
    *tree.command = create_command_node("echo");
    (*tree.command)->next = create_command_node("Hello, world!");

    int result = handle_default_execution(&tree, context);

    cr_assert_eq(result, 1, "Expected result to be 0 for valid simple command, got %d", result);
}

Test(handle_default_execution, command_with_backticks)
{
    shell_context_t *context = create_test_shell_context();
    exec_tree_t tree = {0};

    tree.command = malloc(sizeof(command_token_node_t *));
    *tree.command = create_command_node("echo");
    (*tree.command)->next = create_command_node("`ls`");

    int result = handle_default_execution(&tree, context);

    cr_assert_eq(result, 1, "Expected result to be 0 for command with backticks, got %d", result);
}
