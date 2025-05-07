/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** substitute_globbings
*/

#include "globbings.h"

static bool is_globbing(const char *token)
{
    for (int i = 0; token[i] != '\0'; i++) {
        if (token[i] == '?' || token[i] == '[' || token[i] == '*' ||
            token[i] == '{' || token[i] == '~') {
            return handle_globbings(token, command, show_error);
        }
    }
    return false;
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

static int count_expanded_args(char **args)
{
    int count = 0;
    char **expanded;

    if (args == NULL) {
        return 0;
    }
    for (int i = 0; args[i] != NULL; i++) {
        expanded = handle_globbings(args[i], args[i], false);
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

static int handle_expanded(globbing_t *globbing, int i)
{
    char **expanded = NULL;

    if (is_globbing(globbing->args[i])) {
        expanded = handle_globbings(globbing->args[i],
            globbing->args[0], globbing->show_error);
        if (expanded == NULL) {
            free_result_array(globbing->result, globbing->index);
            return -1;
        }
        globbing->index = copy_expanded_to_result(expanded,
            globbing->result, globbing->index);
        free_expanded(expanded);
    } else {
        globbing->result[globbing->index] = strdup(globbing->args[i]);
        globbing->index++;
    }
    return globbing->index;
}

char **substitute_globbings_in_args(char **args, bool show_error)
{
    int new_size = count_expanded_args(args);
    char **result = malloc(sizeof(char *) * (new_size + 1));
    globbing_t globbing = {result, 0, args, show_error};
    int status = 0;

    if (result == NULL || args == NULL)
        return NULL;
    for (int i = 0; args[i] != NULL; i++) {
        status = handle_expanded(&globbing, i);
        if (status == -1)
            return NULL;
    }
    result[globbing.index] = NULL;
    return result;
}
