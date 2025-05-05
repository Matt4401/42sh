/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** print history
*/


#include <stdio.h>
#include <stdlib.h>

#include "history.h"
#include "shell_context.h"

void print_each_records(const history_record_t *current_record,
    const int record_index)
{
    if (current_record->next != NULL)
        print_each_records(current_record->next, record_index - 1);
    printf("  %d  %s\n", record_index, current_record->line);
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
    current = *shell_context->history->records;
    if (current == NULL)
        return 0;
    print_each_records(current, shell_context->history->nb_records);
    return 0;
}
