/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** subtsitute_aliases
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "shell_context.h"
#include "shell_loop.h"
#include "alias.h"

static char *replace_aliases_in_token(const char *token, alias_t *alias_list)
{
    alias_t *current_alias = alias_list;

    while (current_alias != NULL) {
        if (strcmp(token, current_alias->name) == 0)
            return current_alias->value;
        current_alias = current_alias->next;
    }
    return NULL;
}

static void append_token_to_result(char *result, const char *token)
{
    size_t remaining_space = MAX_INPUT_LENGTH - strlen(result) - 1;

    strncat(result, token, remaining_space);
    remaining_space = MAX_INPUT_LENGTH - strlen(result) - 1;
    strncat(result, " ", remaining_space);
}

static void process_tokens(char *input, alias_t *alias_list, char *result)
{
    char *token;
    char *saveptr;
    char *alias_value;

    token = strtok_r(input, " ", &saveptr);
    while (token != NULL) {
        alias_value = replace_aliases_in_token(token, alias_list);
        if (alias_value)
            append_token_to_result(result, alias_value);
        else
            append_token_to_result(result, token);
        token = strtok_r(NULL, " ", &saveptr);
    }
}

char *substitute_aliases(char *input, shell_context_t *shell_context)
{
    char *result = malloc(MAX_INPUT_LENGTH);
    char *input_copy = strdup(input);
    char *new_input;

    if (!result || !input_copy) {
        free(result);
        free(input_copy);
        return input;
    }
    memset(result, 0, MAX_INPUT_LENGTH);
    process_tokens(input_copy, shell_context->alias_list, result);
    new_input = strdup(result);
    free(result);
    free(input_copy);
    if (new_input) {
        free(input);
        return new_input;
    }
    return input;
}
