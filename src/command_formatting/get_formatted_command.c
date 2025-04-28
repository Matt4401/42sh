/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** get formatted command
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "command_formatting.h"
#include "operators.h"
#include "special_expressions.h"
#include "globbings.h"

const special_expr_t special_expressions[] = {
    {"~", HOME_OG_EXPRESSION_LEN, get_home_directory, HOME_ENV_ERR},
    {"$?", LAST_EXIT_OG_EXPRESSION_LEN, get_last_exit_status, LAST_EXIT_ERR},
    {"!!", LAST_CMD_OG_EXPRESSION_LEN, get_last_command, LAST_CMD_ERR}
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

static void add_formatted_command_token(char **formatted_command,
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
        formatted_command[*formatted_idx] = strndup(token + i, size);
        i += size;
        (*formatted_idx)++;
    }
}

static void expand_token(char **formatted_command,
    const char *token, int *formatted_idx, const char *command)
{
    char **expanded = NULL;

    if (*formatted_idx > 0) {
        command = formatted_command[*formatted_idx - 1];
        expanded = expand_globbing(token, command);
    } else {
        expanded = expand_globbing(token, command);
    }
    if (expanded != NULL) {
        for (int i = 0; expanded[i] != NULL; i++) {
            add_formatted_command_token(formatted_command,
                expanded[i], formatted_idx);
            free(expanded[i]);
        }
        free(expanded);
    } else {
        add_formatted_command_token(formatted_command, token, formatted_idx);
    }
}

char **get_formatted_command(const char *command,
    const shell_context_t *shell_context)
{
    const int nb_command_tokens = count_command_tokens(command);
    char **formatted;
    int formatted_idx = 0;
    char *token;
    char *command_cpy = strdup(command);

    if (command_cpy == NULL || nb_command_tokens == 0)
        return NULL;
    formatted = malloc(sizeof(char *) * (nb_command_tokens * 10 + 1));
    if (formatted == NULL)
        return NULL;
    token = strtok(command_cpy, " \t");
    while (token != NULL) {
        expand_token(formatted, token, &formatted_idx, command_cpy);
        token = strtok(NULL, " \t");
    }
    formatted[formatted_idx] = NULL;
    free(command_cpy);
    translate_command(formatted, shell_context);
    return formatted;
}
