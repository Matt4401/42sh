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

static bool is_space(const char c)
{
    return c == ' ' || c == '\t';
}

static command_token_t *init_command_token(void)
{
    command_token_t *command_token = malloc(sizeof(command_token_t));

    if (command_token == NULL)
        return NULL;
    command_token->token = NULL;
    command_token->inhibitor_intervals = NULL;
    command_token->nb_intervals = 0;
    return command_token;
}

bool concatenate_with_final_token(char **final_token,
    const char *command, const int len)
{
    char *tmp;

    if (*final_token == NULL) {
        *final_token = strndup(command, len);
    } else {
        tmp = realloc(*final_token,
            strlen(*final_token) + sizeof(char) * (len + 1));
        if (tmp == NULL)
            return false;
        *final_token = tmp;
        strncat(*final_token, command, len);
    }
    return true;
}

static bool handle_regular_character(command_token_t *next_token,
    const char *command, int *idx, int *token_len)
{
    if (!concatenate_with_final_token(
        &next_token->token, command + *idx, 1))
        return false;
    (*idx)++;
    (*token_len)++;
    return true;
}

static command_token_t *initialize_token(const char *command)
{
    command_token_t *next_token = init_command_token();
    if (next_token == NULL)
        return NULL;
    return next_token;
}

static int process_special_tokens(const char *command, int *idx, command_token_t *next_token, int *token_len)
{
    int handler_result = 0;

    if (command[*idx] == OPENING_PARENTHESIS) {
        handler_result = handle_parentheses(next_token, command, idx, token_len);
        if (handler_result == -1)
            return -1;
        if (handler_result == 0)
            return 1;
    }
    if (command[*idx] == BACKTICKS_CHAR) {
        handler_result = handle_backticks(next_token, command, idx, token_len);
        if (handler_result == -1)
            return -1;
        if (handler_result == 0)
            return 1;
    }
    return handler_result;
}

static int process_other_tokens(const char *command, int *idx, command_token_t *next_token, int *token_len)
{
    int handler_result;

    handler_result = handle_operators(next_token, command, idx, *token_len == 0);
    if (handler_result <= 0)
        return handler_result;
    handler_result = handle_inhibitors(next_token, command, idx, token_len);
    if (handler_result == -1)
        return -1;
    if (handler_result == 1 && !handle_regular_character(next_token, command, idx, token_len))
        return -1;
    return 1;
}

static int process_token(const char *command, int *idx, command_token_t *next_token, int *token_len)
{
    int handler_result;

    handler_result = process_special_tokens(command, idx, next_token, token_len);
    if (handler_result != 0) { 
        return handler_result;
    }
    return process_other_tokens(command, idx, next_token, token_len);
}

static command_token_t *get_next_token(const char *command, int *idx)
{
    command_token_t *next_token = initialize_token(command);
    int token_len = 0;
    int handler_result;

    if (next_token == NULL)
        return NULL;
    while (!is_space(command[*idx]) && command[*idx] != '\0') {
        handler_result = process_token(command, idx, next_token, &token_len);
        if (handler_result == -1) {
            // printf("%s\n", next_token->token);
            // free_command_token(next_token);
            return NULL;
        }
        if (handler_result == 0)
            continue;
    }
    return next_token;
}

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
    token = get_next_token(command, idx);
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
    printf("token: %s\n", token->token);
    add_token_node(tokenized_command, token);
    return true;
}

command_token_node_t **get_tokenized_command(const char *command)
{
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
