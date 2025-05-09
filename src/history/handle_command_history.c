/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** history
*/
#include "history.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *fix_trailing_spaces(const char *str)
{
    char *result = strdup(str);
    int len;

    if (result == NULL)
        return NULL;
    for (len = strlen(result); len > 0 && isspace(result[len - 1]); len--) {
        result[len - 1] = '\0';
    }
    return result;
}

static int error_message(const char *pattern)
{
    char *result;

    if (pattern[0] == '!' && pattern[1] == '!') {
        printf("0: Event not found.\n");
    } else if (pattern[0] == '!' && pattern[1] != ' ') {
        result = fix_trailing_spaces(pattern + 1);
        printf("%s: Event not found.\n", result);
        free(result);
    } else {
        printf("%s: Command not found.\n", pattern);
    }
    return EXIT_FAILURE;
}

char *get_last_history_line(history_t *history)
{
    history_record_t *last;

    if (history == NULL || history->nb_records == 0)
        return NULL;
    last = history->records[0];
    if (last != NULL && last->line != NULL) {
        return strdup(last->line);
    } else {
        return NULL;
    }
}

char *get_history_line_by_index(history_t *history, const char *pattern)
{
    history_record_t *current_record;
    int index = 0;

    if (history == NULL || pattern == NULL || history->nb_records == 0)
        return NULL;
    index = atoi(pattern + 1);
    if (index <= 0 || index > history->nb_records)
        return NULL;
    current_record = *history->records;
    for (int i = 0; i < history->nb_records - index; i++) {
        if (current_record == NULL || current_record->next == NULL)
            return NULL;
        current_record = current_record->next;
    }
    if (current_record != NULL && current_record->line != NULL)
        return strdup(current_record->line);
    else
        return NULL;
}

char *get_history_line_by_string(history_t *history, const char *pattern)
{
    history_record_t *hist;
    int len = 0;
    char *prefix;

    if (history == NULL || pattern == NULL || history->nb_records == 0)
        return NULL;
    prefix = fix_trailing_spaces(pattern + 1);
    if (prefix == NULL || strlen(prefix) == 0) {
        free(prefix);
        return NULL;
    }
    len = strlen(prefix);
    hist = *history->records;
    while (hist != NULL) {
        if (hist->line != NULL && strncmp(hist->line, prefix, len) == 0) {
            return strdup(hist->line);
        }
        hist = hist->next;
    }
    return NULL;
}

static char *find_history_substitution(const char *pattern, history_t *history)
{
    if (pattern[0] == '!' && pattern[1] == '!') {
        return get_last_history_line(history);
    }
    if (pattern[0] == '!' && isdigit(pattern[1]) != 0) {
        return get_history_line_by_index(history, pattern);
    } else {
        return get_history_line_by_string(history, pattern);
    }
    return NULL;
}

char *handle_history_substitution(const char *command, history_t *history)
{
    char *result;

    if (command == NULL || history == NULL)
        return NULL;
    if (command[0] != '!')
        return strdup(command);
    result = find_history_substitution(command, history);
    if (result == NULL) {
        error_message(command);
        return NULL;
    }
    printf("%s\n", result);
    return result;
}
