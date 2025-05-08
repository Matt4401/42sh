/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** get formatted command
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <criterion/internal/ordered-set.h>

#include "command_tokenizing.h"
#include "operators.h"
#include "special_expressions.h"

const special_expr_t special_expressions[] = {
    {"~", HOME_OG_EXPRESSION_LEN, get_home_directory, HOME_ENV_ERR},
    {"$?", LAST_EXIT_OG_EXPRESSION_LEN, get_last_exit_status, LAST_EXIT_ERR},
    {"!!", LAST_CMD_OG_EXPRESSION_LEN, get_last_command, LAST_CMD_ERR}
};

static bool is_operator_at_index(const char *str)
{
    const operator_t *op = find_operator_reference(str);

    return op != NULL;
}

static char *get_previous_token(command_token_node_t *tokenized_command)
{
    command_token_node_t *last = NULL;

    if (!tokenized_command)
        return NULL;
    last = tokenized_command;
    while (last->next)
        last = last->next;
    if (last->command_token && last->command_token->token)
        return last->command_token->token;
    return NULL;
}

static bool is_invalid_parentheses_sequence(const char *previous_token,
    command_token_t *token, const char *command, int *idx)
{
    int tmp_idx = 0;

    if (!previous_token || !token || !token->token)
        return false;
    if (previous_token[0] == OPENING_PARENTHESIS &&
        token->token[strlen(token->token) - 1] == CLOSING_PARENTHESIS) {
        tmp_idx = *idx;
        while (is_space(command[tmp_idx]))
            tmp_idx++;
        if (command[tmp_idx] && !is_operator_at_index(command + tmp_idx)) {
            fprintf(stderr, "Badly placed ()'s.\n");
            return true;
        }
    }
    return false;
}

static bool skip_spaces_and_check_end(const char *command, int *idx)
{
    while (is_space(command[*idx]))
        (*idx)++;
    return command[*idx] == '\0';
}

static bool add_next_token(command_token_node_t **tokenized_command,
    const char *command, int *idx)
{
    command_token_t *token;
    char *previous_token = NULL;

    if (skip_spaces_and_check_end(command, idx))
        return true;
    previous_token = get_previous_token(*tokenized_command);
    // printf("idx: %d\n", *idx);
    token = get_next_token(command, idx);
    // printf("idx after: %d\n", *idx);
    // printf("token :'%s' previous token: '%s'\n", token->token, previous_token);
    if (!token) {
        free_tokenized_command(tokenized_command);
        return false;
    }
    if (is_invalid_parentheses_sequence(previous_token, token, command, idx)) {
        free(token->token);
        free(token);
        free_tokenized_command(tokenized_command);
        return false;
    }
    // printf("token: '%s'\n", token->token);
    add_token_node(tokenized_command, token);
    return true;
}

command_token_node_t **get_tokenized_command(const char *command)
{
    // printf("commande recu: %s\n", command);
    command_token_node_t **tokenized_command =
        malloc(sizeof(command_token_node_t *));
    int idx = 0;

    if (tokenized_command == NULL)
        return NULL;
    *tokenized_command = NULL;
    while (command[idx] != '\0') {
        if (!add_next_token(tokenized_command, command, &idx))
            return NULL;
    }
    return tokenized_command;
}
