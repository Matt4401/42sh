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

const inhibitor_t inhibitors[] = {
    {SINGLE_QUOTE, "'", "'", SINGLE_QUOTE_LEN},
    {DOUBLE_QUOTE, "\"", "\"", DOUBLE_QUOTE_LEN},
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

static bool concatenate_with_final_token(char **final_token,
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

static int add_inhibitor_content(const inhibitor_t *inhibitor_ref,
    const char *command, char **final_token)
{
    int inhibitor_content_len = 0;

    for (int i = 0; command[i] != '\0' &&
        strncmp(command + i, inhibitor_ref->closing_str,
        inhibitor_ref->len) != 0; i++) {
        inhibitor_content_len++;
    }
    if (command[inhibitor_content_len] == '\0') {
        fprintf(stderr, "Unmatched '%s'\n", inhibitor_ref->opening_str);
        return -1;
    }
    concatenate_with_final_token(final_token, command, inhibitor_content_len);
    return inhibitor_content_len;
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

static int handle_inhibitors(command_token_t *next_token, const char *command,
    int *idx, int *token_len)
{
    const inhibitor_t *inhibitor_ref =
        find_opening_inhibitor_reference(command + *idx);
    int inhibitor_content_len;

    if (inhibitor_ref == NULL)
        return 1;
    inhibitor_content_len = add_inhibitor_content(inhibitor_ref, command +
        *idx + inhibitor_ref->len, &next_token->token);
    if (inhibitor_content_len == -1) {
        free_command_token(next_token);
        return -1;
    }
    add_inhibitor_interval(next_token, inhibitor_ref->type,
        *token_len, *token_len + inhibitor_content_len - 1);
    *idx += inhibitor_content_len + inhibitor_ref->len * 2;
    *token_len += inhibitor_content_len;
    return 0;
}

static int handle_operators(command_token_t *command_token,
    const char *command, int *idx, const bool accept_operator)
{
    const operator_t *operator_ref =
        find_operator_reference(command + *idx);

    if (operator_ref == NULL)
        return 1;
    if (accept_operator) {
        if (!concatenate_with_final_token(&command_token->token,
            command + *idx, operator_ref->len))
            return -1;
        *idx += operator_ref->len;
    }
    return 0;
}

static int handle_parentheses(command_token_t *next_token,
    const char *command, int *idx, int *token_len)
{
    int depth = 1;
    int i = *idx + 1;
    int content_len = 0;

    while (command[i] != '\0') {
        if (command[i] == OPENING_PARENTHESIS)
            depth++;
        else if (command[i] == CLOSING_PARENTHESIS)
            depth--;
        i++;
        if (depth == 0)
            break;
        if (depth < 0) {
            fprintf(stderr, "Too many '%c's.\n", CLOSING_PARENTHESIS);
            return -1;
        }
    }
    if (depth > 0) {
        fprintf(stderr, "Unmatched '%c'\n", OPENING_PARENTHESIS);
        return -1;
    }
    content_len = i - *idx;
    if (command[i] == CLOSING_PARENTHESIS) {
        fprintf(stderr, "Too many '%c's.\n", CLOSING_PARENTHESIS);
        return -1;
    }
    if (!concatenate_with_final_token(&next_token->token, command + *idx,
        content_len))
        return -1;

    *idx += content_len;
    *token_len += content_len;
    return 0;
}

static command_token_t *get_next_token(const char *command, int *idx)
{
    command_token_t *next_token = init_command_token();
    int handler_result;
    int token_len = 0;

    if (next_token == NULL)
        return NULL;
    while (!is_space(command[*idx]) && command[*idx] != '\0') {
        // if (command[*idx] == OPENING_PARENTHESIS) {
        //     handler_result = handle_parentheses(next_token, command, idx, &token_len);
        //     if (handler_result == -1)
        //         return NULL;
        //     if (handler_result == 0)
        //         continue;
        // }
        handler_result = handle_operators(next_token, command,
            idx, token_len == 0);
        if (handler_result <= 0)
            return handler_result == 0 ? next_token : NULL;
        handler_result = handle_inhibitors(next_token, command, idx,
            &token_len);
        if (handler_result == -1)
            return NULL;
        if (handler_result == 1 && !handle_regular_character(next_token,
            command, idx, &token_len))
            return NULL;
    }
    return next_token;
}

static bool add_next_token(command_token_node_t **tokenized_command,
    const char *command, int *idx)
{
    command_token_t *next_token;

    if (!is_space(command[*idx])) {
        next_token = get_next_token(command, idx);
        if (next_token == NULL) {
            free_tokenized_command(tokenized_command);
            return false;
        }
        printf("%s\n", next_token->token);
        add_token_node(tokenized_command, next_token);
    } else
        (*idx)++;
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
