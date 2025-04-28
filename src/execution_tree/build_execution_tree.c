/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** build execution tree
*/

#include <stdio.h>
#include <stdlib.h>

#include "command_formatting.h"
#include "execution_tree.h"
#include "my.h"

const operator_t operators[] = {
    {";", SEMICOLON, 0.0f, SEMICOLON_LEN, handle_semicolon,
        tolerant_null_operand_checker},
    {"&&", AND, 1.0f, AND_LEN, handle_and, and_operator_null_operand_checker},
    {"||", OR, 1.0f, OR_LEN, handle_or, intolerant_null_operand_checker},
    {"|", PIPE, 2.0f, PIPE_LEN, handle_pipe, intolerant_null_operand_checker},
    {">>", DOUBLE_RIGHT_REDIRECTION, 3.0f, DOUBLE_REDIRECTION_LEN,
        handle_double_right_redirection, redirection_null_operand_checker},
    {">", SINGLE_RIGHT_REDIRECTION, 3.0f, SINGLE_REDIRECTION_LEN,
        handle_single_right_redirection, redirection_null_operand_checker},
    {"<<", DOUBLE_LEFT_REDIRECTION, 3.0f, DOUBLE_REDIRECTION_LEN,
        handle_double_left_redirection, redirection_null_operand_checker},
    {"<", SINGLE_LEFT_REDIRECTION, 3.0f, SINGLE_REDIRECTION_LEN,
        handle_single_left_redirection, redirection_null_operand_checker}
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

static bool is_left_redirection(const operator_t *operator)
{
    return operator->id == SINGLE_LEFT_REDIRECTION ||
        operator->id == DOUBLE_LEFT_REDIRECTION;
}

static bool is_right_redirection(const operator_t *operator)
{
    return operator->id == SINGLE_RIGHT_REDIRECTION ||
        operator->id == DOUBLE_RIGHT_REDIRECTION;
}

static bool check_for_ambiguous_output_redirect(
    const operator_t *current_operator, const operator_t *right_operator)
{
    if (right_operator == NULL)
        return true;
    if ((is_right_redirection(current_operator) &&
        is_right_redirection(right_operator)) ||
        (is_left_redirection(current_operator) &&
        is_left_redirection(right_operator))) {
        fprintf(stderr, AMBIGUOUS_OUTPUT_MESSAGE);
        return false;
    }
    return true;
}

static bool check_for_invalid_operator_relations(exec_tree_t *tree_node)
{
    if (!tree_node->operator->null_operand_checker(
        tree_node->left_child == NULL, tree_node->right_child == NULL))
        return false;
    if (!check_for_ambiguous_output_redirect(tree_node->operator, tree_node->
        right_child != NULL ? tree_node->right_child->operator : NULL))
        return false;
    return true;
}

static bool create_new_node(exec_tree_t **new_node, char **command)
{
    *new_node = malloc(sizeof(exec_tree_t));
    if (*new_node == NULL)
        return false;
    init_node(*new_node);
    if (!fill_execution_tree(*new_node, command))
        return false;
    return true;
}

bool fill_execution_tree(exec_tree_t *tree, char **command)
{
    const int operator_idx = get_highest_priority_operator_index(command);
    string_array_split_t *command_split;

    tree->command = command;
    if (operator_idx == -1)
        return true;
    tree->operator = find_operator_reference(command[operator_idx]);
    command_split = split_string_array(command, operator_idx);
    if (command_split->left != NULL &&
        !create_new_node(&tree->left_child, command_split->left))
        return false;
    if (command_split->right != NULL &&
        !create_new_node(&tree->right_child, command_split->right))
        return false;
    free(command_split);
    return check_for_invalid_operator_relations(tree);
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
    if (!fill_execution_tree(tree, formatted_command))
        return NULL;
    return tree;
}
