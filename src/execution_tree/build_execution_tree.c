/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** build execution tree
*/

#include <stdio.h>
#include <stdlib.h>

#include "command_tokenizing.h"
#include "execution_tree.h"

const operator_t operators[] = {
    {";", SEMICOLON, SEMICOLON_PRIORITY, SEMICOLON_LEN, handle_semicolon,
        tolerant_null_operand_checker},
    {"||", OR, OR_PRIORITY, OR_LEN, handle_or,
        intolerant_null_operand_checker},
    {"&&", AND, AND_PRIORITY, AND_LEN, handle_and,
        and_operator_null_operand_checker},
    {"|", PIPE, PIPE_PRIORITY, PIPE_LEN, handle_pipe,
        intolerant_null_operand_checker},
    {">>", DOUBLE_RIGHT_REDIRECTION, REDIRECTION_PRIORITY,
        DOUBLE_REDIRECTION_LEN, handle_double_right_redirection,
        redirection_null_operand_checker},
    {">", SINGLE_RIGHT_REDIRECTION, REDIRECTION_PRIORITY,
        SINGLE_REDIRECTION_LEN, handle_single_right_redirection,
        redirection_null_operand_checker},
    {"<<", DOUBLE_LEFT_REDIRECTION, REDIRECTION_PRIORITY,
        DOUBLE_REDIRECTION_LEN, handle_double_left_redirection,
        redirection_null_operand_checker},
    {"<", SINGLE_LEFT_REDIRECTION, REDIRECTION_PRIORITY,
        SINGLE_REDIRECTION_LEN, handle_single_left_redirection,
        redirection_null_operand_checker},
    {"&", BACKGROUND, BACKGROUND_PRIORITY, BACKGROUND_LEN,
        handle_background, tolerant_null_operand_checker},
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

static bool create_new_node(exec_tree_t **new_node,
    command_token_node_t **command)
{
    *new_node = malloc(sizeof(exec_tree_t));
    if (*new_node == NULL)
        return false;
    init_node(*new_node);
    if (!fill_execution_tree(*new_node, command))
        return false;
    return true;
}

bool fill_execution_tree(exec_tree_t *tree, command_token_node_t **command)
{
    const int operator_idx = get_highest_priority_operator_index(command);
    string_array_split_t *command_split;

    tree->command = command;
    if (operator_idx == -1)
        return true;
    tree->operator = find_operator_reference(
        get_command_n_token(command, operator_idx)->token);
    command_split = split_command(command, operator_idx);
    if (*command_split->left != NULL &&
        !create_new_node(&tree->left_child, command_split->left))
        return false;
    if (*command_split->right != NULL &&
        !create_new_node(&tree->right_child, command_split->right))
        return false;
    free(command_split);
    return check_for_invalid_operator_relations(tree);
}

exec_tree_t *build_execution_tree(command_token_node_t **tokenized_command,
    const shell_context_t *shell_context)
{
    exec_tree_t *tree;

    if (tokenized_command == NULL || shell_context == NULL)
        return NULL;
    tree = malloc(sizeof(exec_tree_t));
    if (tree == NULL) {
        free_tokenized_command(tokenized_command);
        return NULL;
    }
    init_node(tree);
    if (!fill_execution_tree(tree, tokenized_command))
        return NULL;
    return tree;
}
