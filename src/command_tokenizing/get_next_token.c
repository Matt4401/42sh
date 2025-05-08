/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** get_next_token
*/

#include "command_tokenizing.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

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

static int handle_group_expressions(command_token_t *token,
    const char *command, int *idx, int *token_len)
{
    int result;

    if (command[*idx] == OPENING_PARENTHESIS ||
            command[*idx] == BACKTICKS_CHAR) {
        if (command[*idx] == OPENING_PARENTHESIS) {
            result = handle_parentheses(token, command, idx, token_len);
            // printf("idx: %d\n", *idx);
            // printf("token en sortant de parenthesis: %s et result: %d\n", token->token, result);
        } else {
            result = handle_backticks(token, command, idx, token_len);
        }
        if (result == -1)
            return -1;
    }
    return 0;
}

static int handle_token_components(command_token_t *token,
    const char *command, int *idx, int *token_len)
{
    int result;

    result = handle_operators(token, command, idx, *token_len == 0);
    if (result <= 0)
        return result;
    result = handle_inhibitors(token, command, idx, token_len);
    if (result == -1)
        return -1;
    if (result == 1) {
        if (!handle_regular_character(token, command, idx, token_len))
            return -1;
    }
    return 1;
}

command_token_t *get_next_token(const char *command, int *idx)
{
    command_token_t *token = init_command_token();
    int token_len = 0;
    int comp_result;

    if (token == NULL)
        return NULL;
    while (!is_space(command[*idx]) && command[*idx] != '\0') {
        comp_result = handle_group_expressions(token, command, idx, &token_len);
        if (comp_result == -1) {
            return NULL;
        }
        // if (comp_result == 0 && token_len > 0) {
        //     // printf("token en sortant de get next: %s\n", token->token);
        //     return token;
        // }
        // printf("token apres handle group expressions: %s\n", token->token);
        comp_result = handle_token_components(token, command, idx, &token_len);
        // printf("token apres handle token components: %s\n", token->token);
        if (comp_result == -1)
            return NULL;
        if (comp_result == 0)
            return token;
    }
    // printf("token en sortant de get next: %s\n", token->token);
    return token;
}
