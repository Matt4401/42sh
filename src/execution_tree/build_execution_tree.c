/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** build execution tree
*/

#include <stdlib.h>

#include "command_formatting.h"
#include "execution_tree.h"
#include "my.h"

const operator_t operators[] = {
    {";", 0.0f, SEMICOLON_LEN, handle_semicolon},
    {"&&", 1.0f, AND_LEN, handle_and},
    {"||", 1.0f, OR_LEN, handle_or},
    {"|", 2.0f, PIPE_LEN, handle_pipe},
    {">>", 3.0f, DOUBLE_REDIRECTION_LEN, handle_double_right_redirection},
    {">", 3.0f, SINGLE_REDIRECTION_LEN, handle_single_right_redirection},
    {"<<", 3.0f, DOUBLE_REDIRECTION_LEN, handle_double_left_redirection},
    {"<", 3.0f, SINGLE_REDIRECTION_LEN, handle_single_left_redirection}
};

static void init_node(exec_tree_t *node)
{
    if (node == NULL)
        return;
    node->command = NULL;
    node->operator = NULL;
    node->left_child = NULL;
    node->right_child = NULL;
}

static void fill_execution_tree(exec_tree_t *tree, char **command)
{
    const int operator_idx = get_highest_priority_operator_index(command);
    string_array_split_t *command_split;

    tree->command = command;
    if (operator_idx == -1)
        return;
    tree->operator = find_operator_reference(command[operator_idx]);
    command_split = split_string_array(command, operator_idx);
    if (command_split->left != NULL) {
        tree->left_child = malloc(sizeof(exec_tree_t));
        init_node(tree->left_child);
        fill_execution_tree(tree->left_child, command_split->left);
    }
    if (command_split->right != NULL) {
        tree->right_child = malloc(sizeof(exec_tree_t));
        init_node(tree->right_child);
        fill_execution_tree(tree->right_child, command_split->right);
    }
    free(command_split);
}

exec_tree_t *build_execution_tree(const char *command,
    const shell_context_t *shell_context)
{
    char **formatted_command;
    exec_tree_t *tree;

    if (command == NULL || shell_context == NULL)
        return NULL;
    formatted_command = get_formatted_command(command, shell_context);
    if (formatted_command == NULL)
        return NULL;
    tree = malloc(sizeof(exec_tree_t));
    init_node(tree);
    if (tree == NULL) {
        free_double_ptr((void **) formatted_command);
        return NULL;
    }
    fill_execution_tree(tree, formatted_command);
    return tree;
}
