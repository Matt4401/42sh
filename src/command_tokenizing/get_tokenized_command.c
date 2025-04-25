/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** get formatted command
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "command_tokenizing.h"
#include "operators.h"
#include "special_expressions.h"

const special_expr_t special_expressions[] = {
    {"~", HOME_OG_EXPRESSION_LEN, get_home_directory, HOME_ENV_ERR},
    {"$?", LAST_EXIT_OG_EXPRESSION_LEN, get_last_exit_status, LAST_EXIT_ERR},
    {"!!", LAST_CMD_OG_EXPRESSION_LEN, get_last_command, LAST_CMD_ERR}
};

const delimiter_t delimiters[] = {
    {SINGLE_QUOTE, "'", "'"},
    {DOUBLE_QUOTE, "\"", "\""},
};

static int get_next_operator_index(const char *command)
{
    int i = 0;

    while (command[i] != '\0') {
        if (find_operator_reference(command + i) != NULL)
            return i;
        i++;
    }
    return -1;
}

static command_token_t *allocate_new_token(char *token,
    const delimiter_type_t delimiter)
{
    command_token_t *command_token = malloc(sizeof(command_token_t));

    if (command_token == NULL)
        return NULL;
    command_token->token = token;
    command_token->delimiter = delimiter;
    return command_token;
}

static void add_formatted_command_token(command_token_t **formatted_command,
    const char *token, int *formatted_idx)
{
    int i = 0;
    int next_operator_idx;
    const operator_t *operator;
    int size;

    while (token[i] != '\0') {
        operator = find_operator_reference(token + i);
        if (operator != NULL) {
            size = operator->len;
        } else {
            next_operator_idx = get_next_operator_index(token + i);
            size = next_operator_idx == -1 ? strlen(token + i) :
                (size_t) next_operator_idx;
        }
        formatted_command[*formatted_idx] =
            allocate_new_token(strndup(token + i, size), NONE);
        i += size;
        (*formatted_idx)++;
    }
}

command_token_t **get_tokenized_command(const char *command,
    const shell_context_t *shell_context)
{
    const int nb_command_tokens = count_command_tokens(command);
    command_token_t **tokenized;
    int formatted_idx = 0;
    char *token;
    char *command_cpy = strdup(command);

    if (command_cpy == NULL || nb_command_tokens == 0)
        return NULL;
    tokenized = malloc(sizeof(char *) * (nb_command_tokens + 1));
    if (tokenized == NULL)
        return NULL;
    token = strtok(command_cpy, " \t");
    while (token != NULL) {
        add_formatted_command_token(tokenized, token, &formatted_idx);
        token = strtok(NULL, " \t");
    }
    tokenized[nb_command_tokens] = NULL;
    free(command_cpy);
    translate_command(tokenized, shell_context);
    return tokenized;
}
