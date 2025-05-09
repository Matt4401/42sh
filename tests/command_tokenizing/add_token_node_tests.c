/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for add_token_node function
*/

#include <criterion/criterion.h>
#include <stdlib.h>
#include "command_tokenizing.h"

static command_token_t *create_test_command_token(void)
{
    command_token_t *command_token = malloc(sizeof(command_token_t));
    if (!command_token)
        return NULL;
    command_token->nb_intervals = 0;
    command_token->inhibitor_intervals = NULL;
    return command_token;
}

static void free_command_token_list(command_token_node_t *head)
{
    command_token_node_t *current = head;
    command_token_node_t *next;

    while (current != NULL) {
        next = current->next;
        free(current->command_token);
        free(current);
        current = next;
    }
}

Test(add_token_node, add_to_empty_list)
{
    command_token_node_t *tokenized = NULL;
    command_token_t *new_token = create_test_command_token();
    cr_assert_not_null(new_token, "Failed to allocate new_token");

    add_token_node(&tokenized, new_token);

    cr_assert_not_null(tokenized, "Expected tokenized list to not be NULL");
    cr_assert_eq(tokenized->command_token, new_token, "Expected new_token to be added to the list");
    cr_assert_null(tokenized->next, "Expected next node to be NULL");

    free_command_token_list(tokenized);
}

Test(add_token_node, add_to_non_empty_list)
{
    command_token_node_t *tokenized = NULL;
    command_token_t *first_token = create_test_command_token();
    command_token_t *second_token = create_test_command_token();
    cr_assert_not_null(first_token, "Failed to allocate first_token");
    cr_assert_not_null(second_token, "Failed to allocate second_token");

    add_token_node(&tokenized, first_token);
    add_token_node(&tokenized, second_token);

    cr_assert_not_null(tokenized, "Expected tokenized list to not be NULL");
    cr_assert_eq(tokenized->command_token, first_token, "Expected first_token to be the first node");
    cr_assert_not_null(tokenized->next, "Expected second node to not be NULL");
    cr_assert_eq(tokenized->next->command_token, second_token, "Expected second_token to be the second node");
    cr_assert_null(tokenized->next->next, "Expected no more nodes after the second");

    free_command_token_list(tokenized);
}

Test(add_token_node, null_tokenized_list)
{
    command_token_t *new_token = create_test_command_token();
    cr_assert_not_null(new_token, "Failed to allocate new_token");

    add_token_node(NULL, new_token);

    free(new_token);
}
