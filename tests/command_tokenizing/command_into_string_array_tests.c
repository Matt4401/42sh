/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for command_into_string_array function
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

Test(command_into_string_array, convert_single_node)
{
    command_token_node_t *command_list = create_command_node("ls");
    cr_assert_not_null(command_list, "Failed to create command node");

    char **result = command_into_string_array(&command_list);

    cr_assert_not_null(result, "Expected result to not be NULL");
    cr_assert_str_eq(result[0], "ls", "Expected first element to be 'ls'");
    cr_assert_null(result[1], "Expected second element to be NULL");

    free(result);
    free_command_list(command_list);
}

Test(command_into_string_array, convert_multiple_nodes)
{
    command_token_node_t *command_list = create_command_node("ls");
    command_list->next = create_command_node("-l");
    command_list->next->next = create_command_node("/home");

    char **result = command_into_string_array(&command_list);

    cr_assert_not_null(result, "Expected result to not be NULL");
    cr_assert_str_eq(result[0], "ls", "Expected first element to be 'ls'");
    cr_assert_str_eq(result[1], "-l", "Expected second element to be '-l'");
    cr_assert_str_eq(result[2], "/home", "Expected third element to be '/home'");
    cr_assert_null(result[3], "Expected fourth element to be NULL");

    free(result);
    free_command_list(command_list);
}

Test(command_into_string_array, empty_list)
{
    command_token_node_t *command_list = NULL;

    char **result = command_into_string_array(&command_list);

    cr_assert_not_null(result, "Expected result to not be NULL");
    cr_assert_null(result[0], "Expected first element to be NULL for empty list");

    free(result);
}
