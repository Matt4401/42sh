/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** substitute_globbings
*/

#include "globbings.h"
#include "special_expressions.h"

char **expand_globbing(const char *token, const char *command, bool show_error)
{
    for (int i = 0; token[i] != '\0'; i++) {
        if (token[i] == '?' || token[i] == '[' || token[i] == '*' ||
            token[i] == '{') {
            return handle_globbings(token, command, show_error);
        }
    }
    return NULL;
}

static void free_expanded(char **expanded)
{
    if (expanded == NULL) {
        return;
    }
    for (int j = 0; expanded[j] != NULL; j++) {
        free(expanded[j]);
    }
    free(expanded);
}

static int count_expanded(char **expanded)
{
    int count = 0;

    for (int j = 0; expanded[j] != NULL; j++) {
        count++;
    }
    return count;
}

static int count_expanded_args(char **args, bool show_error)
{
    int count = 0;
    char **expanded;

    if (args == NULL) {
        return 0;
    }
    for (int i = 0; args[i] != NULL; i++) {
        expanded = expand_globbing(args[i], args[i], show_error);
        if (expanded != NULL) {
            count += count_expanded(expanded);
            free_expanded(expanded);
        } else {
            count++;
        }
    }
    return count;
}

static int copy_expanded_to_result(char **expanded, char **result, int index)
{
    for (int j = 0; expanded[j] != NULL; j++) {
        result[index] = strdup(expanded[j]);
        index++;
    }
    return index;
}

char **substitute_globbings_in_args(char **args, bool show_error)
{
    int new_size = count_expanded_args(args, show_error);
    char **result = malloc(sizeof(char *) * (new_size + 1));
    char **expanded;
    int index = 0;

    if (result == NULL || args == NULL)
        return NULL;
    for (int i = 0; args[i] != NULL; i++) {
        expanded = expand_globbing(args[i], args[i], false);
        if (expanded != NULL) {
            index = copy_expanded_to_result(expanded, result, index);
            free_expanded(expanded);
        } else {
            result[index] = strdup(args[i]);
            index++;
        }
    }
    result[index] = NULL;
    return result;
}
