/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** test history
*/

#include <criterion/criterion.h>

#include "history.h"

// Normal uses

Test(history, create_history)
{
    const history_t *history = create_history();

    cr_assert_not_null(history);
    cr_assert_not_null(history->records);
    cr_assert_null(*history->records);
    cr_assert_eq(history->nb_records, 0);
}

Test(history, add_one_record)
{
    history_t *history = create_history();

    cr_assert_not_null(history);
    add_history_record(history, "ls -l");
    cr_assert_eq(history->nb_records, 1);
    cr_assert_str_eq((*history->records)->line, "ls -l");
    cr_assert_null((*history->records)->next);
}

Test(history, add_multiple_records)
{
    history_t* history = create_history();
    history_record_t *current_record;

    cr_assert_not_null(history);
    add_history_record(history, "ls -l");
    add_history_record(history, "cd not_a_dir");
    add_history_record(history, "./send_sig 11");
    current_record = *history->records;
    cr_assert_not_null(current_record);
    cr_assert_str_eq(current_record->line, "./send_sig 11");
    cr_assert_not_null(current_record->next);
    current_record = current_record->next;
    cr_assert_str_eq(current_record->line, "cd not_a_dir");
    cr_assert_not_null(current_record->next);
    current_record = current_record->next;
    cr_assert_str_eq(current_record->line, "ls -l");
    cr_assert_null(current_record->next);
}

Test(history, free_empty_history)
{
    history_t* history = create_history();

    free_history(history);
}

Test(history, free_history)
{
    history_t* history = create_history();

    add_history_record(history, "ls -l");
    add_history_record(history, "echo coucou");
    free_history(history);
}

// Error handling

Test(history, add_with_null_history)
{
    add_history_record(NULL, "ls -l");
}

Test(history, add_with_null_command)
{
    history_t* history = create_history();

    cr_assert_not_null(history);
    add_history_record(history, NULL);
}

Test(history, free_with_null_history)
{
    free_history(NULL);
}

// command tests

Test(history, handle_substitution_last_command)
{
    history_t *history = create_history();
    char *result;

    add_history_record(history, "ls");
    add_history_record(history, "history");

    result = handle_history_substitution("!!", history);
    cr_assert_str_eq(result, "history");
    free(result);
    free_history(history);
}

Test(history, handle_substitution_by_index)
{
    history_t *history = create_history();
    char *result;

    add_history_record(history, "ls -l");
    add_history_record(history, "other command");

    result = handle_history_substitution("!1", history);
    cr_assert_str_eq(result, "ls -l");
    free(result);
    free_history(history);
}

Test(history, handle_substitution_by_prefix)
{
    history_t *history = create_history();
    char *result;

    add_history_record(history, "ls -l");
    add_history_record(history, "cd test");

    result = handle_history_substitution("!cd", history);
    cr_assert_str_eq(result, "cd test");
    free(result);
    free_history(history);
}

Test(history, handle_substitution_invalid_pattern)
{
    history_t *history = create_history();
    char *result;

    add_history_record(history, "ls -l");

    result = handle_history_substitution("!999", history);
    cr_assert_null(result);
    free_history(history);
}

Test(history, get_last_line_empty_history)
{
    history_t *history = create_history();
    char *result = get_last_history_line(history);

    cr_assert_null(result);
    free_history(history);
}

Test(history, get_last_line_one_record)
{
    history_t *history = create_history();
    char *result;

    add_history_record(history, "ls -l");

    result = get_last_history_line(history);
    cr_assert_str_eq(result, "ls -l");
    free(result);
    free_history(history);
}

Test(history, get_last_line_multiple_records)
{
    history_t *history = create_history();
    char *result;

    add_history_record(history, "ls -l");
    add_history_record(history, "echo Hello");

    result = get_last_history_line(history);
    cr_assert_str_eq(result, "echo Hello");
    free(result);
    free_history(history);
}

Test(history, get_line_by_invalid_index)
{
    history_t *history = create_history();
    char *result;

    add_history_record(history, "ls -l");

    result = get_history_line_by_index(history, "!999");
    cr_assert_null(result);
    free_history(history);
}

Test(history, get_line_by_valid_prefix)
{
    history_t *history = create_history();
    char *result;

    add_history_record(history, "ls -l");
    add_history_record(history, "cd not_a_dir");

    result = get_history_line_by_string(history, "!cd");
    cr_assert_str_eq(result, "cd not_a_dir");
    free(result);
    free_history(history);
}

Test(history, get_line_by_invalid_prefix)
{
    history_t *history = create_history();
    char *result;

    add_history_record(history, "ls -l");

    result = get_history_line_by_string(history, "!xyz");
    cr_assert_null(result);
    free_history(history);
}
