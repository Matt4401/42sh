/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for build_execution_tree function
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdlib.h>
#include <string.h>
#include "execution_tree.h"
#include "command_tokenizing.h"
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

static void free_test_shell_context(shell_context_t *context)
{
    free(context->env);
    free(context);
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
        current = next;
    }
}

Test(build_execution_tree, simple_command)
{
    shell_context_t *context = create_test_shell_context();
    command_token_node_t *command_list = create_command_node("ls");

    exec_tree_t *tree = build_execution_tree(&command_list, context);

    cr_assert_not_null(tree, "Expected tree to not be NULL");
    cr_assert_not_null(tree->command, "Expected tree->command to not be NULL");
    cr_assert_null(tree->operator, "Expected tree->operator to be NULL");
    cr_assert_null(tree->left_child, "Expected tree->left_child to be NULL");
    cr_assert_null(tree->right_child, "Expected tree->right_child to be NULL");

    free_execution_tree(tree);
    free_test_shell_context(context);
}

Test(build_execution_tree, command_with_operator)
{
    shell_context_t *context = create_test_shell_context();
    command_token_node_t *command_list = create_command_node("ls");
    command_list->next = create_command_node(";");
    command_list->next->next = create_command_node("echo");

    exec_tree_t *tree = build_execution_tree(&command_list, context);

    cr_assert_not_null(tree, "Expected tree to not be NULL");
    cr_assert_not_null(tree->operator, "Expected tree->operator to not be NULL");
    cr_assert_str_eq(tree->operator->operator, ";", "Expected operator to be ';'");
    cr_assert_not_null(tree->left_child, "Expected tree->left_child to not be NULL");
    cr_assert_not_null(tree->right_child, "Expected tree->right_child to not be NULL");

    free_execution_tree(tree);
    free_test_shell_context(context);
}

Test(build_execution_tree, null_tokenized_command)
{
    shell_context_t *context = create_test_shell_context();

    exec_tree_t *tree = build_execution_tree(NULL, context);

    cr_assert_null(tree, "Expected tree to be NULL for NULL tokenized_command");

    free_test_shell_context(context);
}

Test(build_execution_tree, null_shell_context)
{
    command_token_node_t *command_list = create_command_node("ls");

    exec_tree_t *tree = build_execution_tree(&command_list, NULL);

    cr_assert_null(tree, "Expected tree to be NULL for NULL shell_context");

    free_command_list(command_list);
}

Test(build_execution_tree, invalid_operator_relations, .init = cr_redirect_stderr)
{
    shell_context_t *context = create_test_shell_context();
    command_token_node_t *command_list = create_command_node("ls");
    command_list->next = create_command_node(">");
    command_list->next->next = create_command_node(">");

    exec_tree_t *tree = build_execution_tree(&command_list, context);

    cr_assert_null(tree, "Expected tree to be NULL for invalid operator relations");

    free_command_list(command_list);
    free_test_shell_context(context);
}
