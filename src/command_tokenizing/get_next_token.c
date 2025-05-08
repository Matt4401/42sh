/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** get_next_token
*/

#include "command_tokenizing.h"
#include "execution_tree.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>

bool is_space(const char c)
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

static int process_special_tokens(const char *command, int *idx,
    command_token_t *next_token, int *token_len)
{
    int handler_res = 0;

    if (command[*idx] == OPENING_PARENTHESIS) {
        handler_res = handle_parentheses(next_token, command, idx, token_len);
        if (handler_res == -1)
            return -1;
        if (handler_res == 0)
            return 1;
    }
    if (command[*idx] == BACKTICKS_CHAR) {
        handler_res = handle_backticks(next_token, command, idx, token_len);
        if (handler_res == -1)
            return -1;
        if (handler_res == 0)
            return 1;
    }
    return handler_res;
}

static int process_other_tokens(const char *command, int *idx,
    command_token_t *next_token, int *token_len)
{
    int handler_res;

    handler_res = handle_operators(next_token, command, idx,
        *token_len == 0);
    if (handler_res <= 0)
        return handler_res;
    handler_res = handle_inhibitors(next_token, command, idx, token_len);
    if (handler_res == -1)
        return -1;
    if (handler_res == 1 && !handle_regular_character(next_token,
        command, idx, token_len))
        return -1;
    return 1;
}

static int process_token(const char *command, int *idx,
    command_token_t *next_token, int *token_len)
{
    int handler_res;

    handler_res = process_special_tokens(command, idx,
        next_token, token_len);
    if (handler_res != 0) {
        return handler_res;
    }
    return process_other_tokens(command, idx, next_token, token_len);
}

command_token_t *get_next_token(const char *command, int *idx,
    environment_t *env)
{
    command_token_t *next_token = init_command_token();
    int token_len = 0;
    int handler_res;

    if (next_token == NULL)
        return NULL;
    while (!is_space(command[*idx]) && command[*idx] != '\0') {
        handler_res = process_token(command, idx, next_token, &token_len);
        if (handler_res == -1)
            return NULL;
        if (handler_res == 0)
            return next_token;
    }
    return expand_token_with_vars(env, next_token, idx);
}
