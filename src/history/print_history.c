/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** print history
*/


#include <stdio.h>
#include <stdlib.h>

#include "env.h"
#include "history.h"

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

int print_history(char **command, const int nb_args, environment_t *envp,
    history_t *history)
{
    history_record_t *current;

    if (command == NULL || nb_args == 0 || envp == NULL ||
        history == NULL || history->records == NULL) {
        return EXIT_FAILURE;
    }
    current = *history->records;
    if (current == NULL)
        return 0;
    print_each_records(current, history->nb_records, history->nb_records);
    return 0;
}
