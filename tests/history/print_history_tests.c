/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for print_history function
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "shell_context.h"
#include "history.h"
#include "builtin_commands.h"

static shell_context_t *create_test_shell_context(void)
{
    shell_context_t *context = malloc(sizeof(shell_context_t));
    history_t *history = malloc(sizeof(history_t));
    history_record_t **records = malloc(sizeof(history_record_t *));

    *records = NULL;
    history->records = records;
    history->nb_records = 0;

    context->env = NULL;
    context->history = history;

    return context;
}

static void free_test_shell_context(shell_context_t *context)
{
    history_record_t *current = *context->history->records;
    history_record_t *next;

    while (current != NULL) {
        next = current->next;
        free(current->line);
        free(current);
        current = next;
    }

    free(context->history->records);
    free(context->history);
    free(context);
}

Test(print_history, no_history_records)
{
    shell_context_t *context = create_test_shell_context();

    cr_redirect_stdout();
    int result = print_history(NULL, 0, context);

    cr_assert_eq(result, EXIT_FAILURE, "Expected result to be EXIT_FAILURE for no history records");
    cr_assert_stdout_eq_str("", "Expected no output for no history records");

    free_test_shell_context(context);
}

