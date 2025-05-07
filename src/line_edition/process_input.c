/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** process_input
*/

#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>

#include "line_edition.h"
#include "shell_loop.h"

static bool handle_newline(char *input, int *length, char c)
{
    if (c == '\n') {
        input[*length] = '\0';
        write(1, "\n", 1);
        return true;
    }
    return false;
}

static void handle_printable_character(char *input,
    int *length, int *cursor_pos, char c)
{
    if (*length < MAX_INPUT_LENGTH - 1)
        insert_character(input, length, cursor_pos, c);
}

static void handle_ctrl_d(char *input, int *length, int *cursor_pos)
{
    if (*length > 0) {
        delete_character(input, length, cursor_pos);
    } else {
        write(1, "exit\n", 5);
        exit(0);
    }
}

static void handle_ctrl_k(char *input, int *length, int *cursor_pos)
{
    if (*cursor_pos < *length) {
        input[*cursor_pos] = '\0';
        *length = *cursor_pos;
        write(1, CLEAR_LINE_END, 3);
    }
}

static void handle_ctrl_u(char *input, int *length, int *cursor_pos)
{
    int chars_to_remove;

    if (*cursor_pos > 0) {
        chars_to_remove = *cursor_pos;
        for (int i = 0; i < chars_to_remove; i++)
            write(1, "\b \b", 3);
        for (int i = chars_to_remove; i < *length; i++)
            input[i - chars_to_remove] = input[i];
        *length -= chars_to_remove;
        *cursor_pos = 0;
        input[*length] = '\0';
        write(1, CLEAR_LINE_END, 3);
        write(1, input, *length);
        for (int i = *length; i > *cursor_pos; i--)
            write(1, "\b", 1);
    }
}

static void handle_ctrl_w(char *input, int *length, int *cursor_pos)
{
    int start = *cursor_pos;
    int chars_to_remove;

    while (start > 0 && (input[start - 1] == ' ' || input[start - 1] == '\t'))
        start--;
    while (start > 0 && input[start - 1] != ' ' && input[start - 1] != '\t')
        start--;
    chars_to_remove = *cursor_pos - start;
    if (chars_to_remove > 0) {
        for (int i = 0; i < chars_to_remove; i++)
            write(1, "\b \b", 3);
        for (int i = *cursor_pos; i < *length; i++)
            input[start + i - *cursor_pos] = input[i];
        *length -= chars_to_remove;
        *cursor_pos = start;
        input[*length] = '\0';
        write(1, CLEAR_LINE_END, 3);
        for (int i = *length; i > *cursor_pos; i--)
            write(1, "\b", 1);
    }
}

static void handle_control_keys(char *input, int *length,
    int *cursor_pos, char c)
{
    static const control_key_handler_entry_t control_key_handlers[] = {
        {CTRL_K, handle_ctrl_k},
        {CTRL_D, handle_ctrl_d},
        {CTRL_U, handle_ctrl_u},
        {CTRL_W, handle_ctrl_w},
        {0, NULL}
    };

    for (int i = 0; control_key_handlers[i].handler != NULL; i++) {
        if (control_key_handlers[i].key == c) {
            control_key_handlers[i].handler(input, length, cursor_pos);
            return;
        }
    }
    if (c == CTRL_A)
        move_cursor_to_start(cursor_pos);
    if (c == CTRL_E)
        move_cursor_to_end(cursor_pos, *length);
}

static void handle_special_character(autocomplete_context_t *ctx, char c)
{
    if (c == '\t') {
        if (*ctx->last_was_tab)
            autocomplete(ctx);
        else
            *ctx->last_was_tab = true;
    } else {
        *ctx->last_was_tab = false;
        handle_control_keys(ctx->input, ctx->length, ctx->cursor_pos, c);
    }
}

void process_input(char *input, int *length,
    int *cursor_pos, history_t *history)
{
    char c;
    static bool last_was_tab = false;
    history_record_t *current_history_record = NULL;
    autocomplete_context_t ctx = {input, length, cursor_pos, &last_was_tab,
        NULL, 0, NULL, 0};

    while (read(0, &c, 1) == 1) {
        if (handle_newline(ctx.input, ctx.length, c))
            break;
        if (c == 127)
            delete_character(ctx.input, ctx.length, ctx.cursor_pos);
        if (c == 27)
            handle_escape_sequence(&ctx, history, &current_history_record);
        if (c < 32)
            handle_special_character(&ctx, c);
        if (c >= 32 && c <= 126) {
            *ctx.last_was_tab = false;
            handle_printable_character(ctx.input,
                ctx.length, ctx.cursor_pos, c);
        }
    }
}
