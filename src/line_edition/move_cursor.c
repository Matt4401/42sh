/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** cursor_move
*/

#include "line_edition.h"

#include <stdbool.h>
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
