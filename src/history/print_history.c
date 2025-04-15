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
    printf("%6d\t%d:%d\t%s\n", record_index, current_time_info->tm_hour,
        current_time_info->tm_min, current_record->line);
}

static history_record_t *get_first_record_to_print(
    history_record_t *last_record, const int nb_records)
{
    int remaining_records = nb_records;
    history_record_t *current_record = last_record;

    while (remaining_records > NB_RECORDS_TO_PRINT) {
        current_record = current_record->next;
        remaining_records--;
    }
    return current_record;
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
    printf("%d\n", history->nb_records);
    print_each_records(current, history->nb_records, history->nb_records);
    return 0;
}
