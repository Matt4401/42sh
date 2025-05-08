/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** print history
*/


#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#include "shell_context.h"

static int history_error_message(char **command)
{
    for (int i = 0; command[1][i] != '\0'; i++) {
        if (isdigit(command[1][i]) == 0) {
            printf("history: Badly formed number.\n");
            return 1;
        }
    }
    return 0;
}

void print_each_records(const history_record_t *current_record,
    const int record_index, const int nb_records)
{
    const struct tm *current_time_info;

    if (current_record->next != NULL &&
        record_index > nb_records - NB_RECORDS_TO_PRINT + 1)
        print_each_records(current_record->next, record_index - 1, nb_records);
    current_time_info = localtime(&current_record->execution_time);
    printf("%6d\t%02d:%02d\t%s\n", record_index, current_time_info->tm_hour,
        current_time_info->tm_min, current_record->line);
}

int print_history(char **command, const int nb_args,
    shell_context_t *shell_context)
{
    history_record_t *current;

    if (command == NULL || nb_args == 0 || shell_context->env == NULL ||
        shell_context->history == NULL ||
        shell_context->history->records == NULL) {
        return EXIT_FAILURE;
    }
    if (nb_args > 1 && history_error_message(command) == 1) {
        return EXIT_FAILURE;
    }
    current = *shell_context->history->records;
    if (current == NULL)
        return 0;
    print_each_records(current, shell_context->history->nb_records,
        shell_context->history->nb_records);
    return 0;
}
