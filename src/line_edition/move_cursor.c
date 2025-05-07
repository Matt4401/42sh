/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** cursor_move
*/


#include "history.h"
#include "line_edition.h"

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

static void handle_history_navigation(autocomplete_context_t *ctx,
    history_record_t **current_history_record,
    history_record_t *(*navigate)(history_record_t *), history_t *history)
{
    if (history && current_history_record) {
        *current_history_record = navigate(*current_history_record);
        if (*current_history_record) {
            strcpy(ctx->input, (*current_history_record)->line);
            *ctx->length = strlen(ctx->input);
            *ctx->cursor_pos = *ctx->length;
            for (int i = 0; i < *ctx->length; i++)
                write(1, "\b \b", 3);
            write(1, ctx->input, *ctx->length);
        }
    }
}

void handle_escape_sequence(autocomplete_context_t *ctx, history_t *history,
    history_record_t **current_history_record)
{
    char seq[2];

    if (read(0, seq, 2) == 2 && seq[0] == '[') {
        if (seq[1] == 'D')
            move_cursor_left(ctx->cursor_pos);
        if (seq[1] == 'C')
            move_cursor_right(ctx->cursor_pos, *ctx->length);
        if (seq[1] == 'A')
            handle_history_navigation(ctx, current_history_record,
            get_previous_history_record, history);
        if (seq[1] == 'B')
            handle_history_navigation(ctx, current_history_record,
            get_next_history_record, history);
    }
}
