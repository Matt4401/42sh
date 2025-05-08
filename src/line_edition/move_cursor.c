/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** cursor_move
*/

#include "line_edition.h"
#include "shell_loop.h"

#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>

static void move_cursor_left(int *cursor_pos)
{
    if (*cursor_pos > 0) {
        (*cursor_pos)--;
        write(1, MOVE_CURSOR_LEFT, 3);
    }
}

static void move_cursor_right(int *cursor_pos, int length)
{
    if (*cursor_pos < length) {
        (*cursor_pos)++;
        write(1, MOVE_CURSOR_RIGHT, 3);
    }
}

void move_cursor_to_start(int *cursor_pos)
{
    while (*cursor_pos > 0) {
        (*cursor_pos)--;
        write(1, MOVE_CURSOR_LEFT, 3);
    }
}

void move_cursor_to_end(int *cursor_pos, int length)
{
    while (*cursor_pos < length) {
        (*cursor_pos)++;
        write(1, MOVE_CURSOR_RIGHT, 3);
    }
}

static void save_current_input_state(autocomplete_context_t *ctx,
    int *saved_cursor_pos, char *saved_input)
{
    strncpy(saved_input, ctx->input, MAX_INPUT_LENGTH - 1);
    saved_input[MAX_INPUT_LENGTH - 1] = '\0';
    *saved_cursor_pos = *ctx->cursor_pos;
}

static void restore_saved_input_state(autocomplete_context_t *ctx,
    const char *saved_input, int saved_cursor_pos, bool *navigating)
{
    int current_cmd_length = *ctx->length;
    int cursor_diff;

    for (int i = 0; i < current_cmd_length; i++)
        write(1, "\b \b", 3);
    strcpy(ctx->input, saved_input);
    *ctx->length = strlen(ctx->input);
    write(1, ctx->input, *ctx->length);
    cursor_diff = *ctx->length - saved_cursor_pos;
    for (int i = 0; i < cursor_diff; i++)
        write(1, "\b", 1);
    write(1, CLEAR_LINE_END, 3);
    *ctx->cursor_pos = saved_cursor_pos;
    *navigating = false;
}

static void update_input_with_history(autocomplete_context_t *ctx,
    history_record_t *record)
{
    for (int i = 0; i < *ctx->length; i++)
        write(1, "\b \b", 3);
    strncpy(ctx->input, record->line, MAX_INPUT_LENGTH - 1);
    ctx->input[MAX_INPUT_LENGTH - 1] = '\0';
    *ctx->length = strlen(ctx->input);
    *ctx->cursor_pos = *ctx->length;
    write(1, ctx->input, *ctx->length);
}

static void navigate_history(autocomplete_context_t *ctx,
    history_record_t **current_position,
    history_record_t *(*navigate)(history_record_t *))
{
    history_record_t *prev;
    history_record_t *next;

    if (navigate == get_previous_history_record &&
        *current_position != NULL) {
        next = (*current_position)->next;
        if (next != NULL)
            *current_position = next;
    }
    if (navigate == get_next_history_record &&
        *current_position != NULL) {
        prev = (*current_position)->previous;
        if (prev != NULL) {
            *current_position = prev;
        } else {
            *current_position = NULL;
        }
    }
    if (*current_position != NULL)
        update_input_with_history(ctx, *current_position);
}

static void handle_history_navigation(autocomplete_context_t *ctx,
    history_record_t *(*navigate)(history_record_t *), history_t *history)
{
    static history_record_t *current_position = NULL;
    static char svd_ipt[MAX_INPUT_LENGTH] = {0};
    static int svd_crsr_pos = 0;
    static bool navigating = false;

    if (!navigating && history && history->records) {
        save_current_input_state(ctx, &svd_crsr_pos, svd_ipt);
        if (navigate == get_previous_history_record) {
            current_position = *history->records;
            navigating = true;
            update_input_with_history(ctx, current_position);
            return;
        }
    }
    if (navigating && history && history->records) {
        navigate_history(ctx, &current_position, navigate);
        if (!current_position && navigate == get_next_history_record)
            restore_saved_input_state(ctx, svd_ipt, svd_crsr_pos, &navigating);
    }
}

static void handle_delete_key(autocomplete_context_t *ctx, char *seq)
{
    if (read(0, &seq[2], 1) == 1 && seq[2] == '~')
        delete_character_at_cursor(ctx->input, ctx->length, ctx->cursor_pos);
}

void handle_escape_sequence(autocomplete_context_t *ctx, history_t *history)
{
    char seq[3] = {0};

    if (read(0, seq, 2) == 2 && seq[0] == '[') {
        if (seq[1] == 'D')
            move_cursor_left(ctx->cursor_pos);
        if (seq[1] == 'C')
            move_cursor_right(ctx->cursor_pos, *ctx->length);
        if (seq[1] == 'A')
            handle_history_navigation(ctx,
            get_previous_history_record, history);
        if (seq[1] == 'B')
            handle_history_navigation(ctx,
            get_next_history_record, history);
        if (seq[1] == '3')
            handle_delete_key(ctx, seq);
    }
}
