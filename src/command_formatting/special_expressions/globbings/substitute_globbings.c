/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** substitute_globbings
*/

#include "globbings.h"
#include "special_expressions.h"

char **expand_globbing(const char *token, const char *command)
{
    for (int i = 0; token[i] != '\0'; i++) {
        if (token[i] == '?') {
            return handle_question_mark(token, command);
        }
    }
    return NULL;
}
