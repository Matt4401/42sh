/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** get formatted command
*/

#include <stdlib.h>
#include <string.h>

#include "command_formatting.h"
#include "my.h"
#include "operators.h"

static int count_word_tokens(const char *word)
{
    int nb_tokens = 0;
    const operator_t *operator;
    int i = 0;

    while (word[i] != '\0') {
        operator = find_operator_reference(word + i);
        if (operator == NULL && i == 0)
            nb_tokens++;
        if (operator == NULL) {
            i++;
            continue;
        }
        nb_tokens++;
        if (word[i + operator->len] != '\0' &&
            find_operator_reference(word + operators->len) == NULL) {
            nb_tokens++;
        }
        i += operators->len;
    }
    return nb_tokens;
}

int count_command_tokens(const char *command)
{
    int nb_tokens = 0;
    char *command_cpy = my_strdup(command);
    char *token;

    if (command_cpy == NULL)
        return 0;
    token = strtok(command_cpy, " \t");
    while (token != NULL) {
        nb_tokens += count_word_tokens(token);
        token = strtok(NULL, " \t");
    }
    free(command_cpy);
    return nb_tokens;
}
