/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for get_command_n_token function
*/

#include <criterion/criterion.h>
#include <stdlib.h>
#include <string.h>
#include "command_tokenizing.h"

static command_token_node_t *create_command_node(const char *token)
{
    command_token_node_t *node = malloc(sizeof(command_token_node_t));
    command_token_t *command_token = malloc(sizeof(command_token_t));

    if (!node || !command_token)
        return NULL;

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

Test(get_command_n_token, valid_index)
{
    command_token_node_t *command_list = create_command_node("ls");
    command_list->next = create_command_node("-l");
    command_list->next->next = create_command_node("/home");

    command_token_t *result = get_command_n_token(&command_list, 1);

    cr_assert_not_null(result, "Expected result to not be NULL");
    cr_assert_str_eq(result->token, "-l", "Expected token to be '-l', got '%s'", result->token);

    free_command_list(command_list);
}

Test(get_command_n_token, first_index)
{
    command_token_node_t *command_list = create_command_node("ls");
    command_list->next = create_command_node("-l");

    command_token_t *result = get_command_n_token(&command_list, 0);

    cr_assert_not_null(result, "Expected result to not be NULL");
    cr_assert_str_eq(result->token, "ls", "Expected token to be 'ls', got '%s'", result->token);

    free_command_list(command_list);
}

Test(get_command_n_token, out_of_bounds_index)
{
    command_token_node_t *command_list = create_command_node("ls");
    command_list->next = create_command_node("-l");

    command_token_t *result = get_command_n_token(&command_list, 5);

    cr_assert_null(result, "Expected result to be NULL for out-of-bounds index");

    free_command_list(command_list);
}

Test(get_command_n_token, negative_index)
{
    command_token_node_t *command_list = create_command_node("ls");
    command_list->next = create_command_node("-l");

    command_token_t *result = get_command_n_token(&command_list, -1);

    cr_assert_null(result, "Expected result to be NULL for negative index");

    free_command_list(command_list);
}

Test(get_command_n_token, null_command_list)
{
    command_token_node_t *command_list = NULL;

    command_token_t *result = get_command_n_token(&command_list, 0);

    cr_assert_null(result, "Expected result to be NULL for NULL command list");
}