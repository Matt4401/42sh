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

void handle_escape_sequence(int *cursor_pos, int length)
{
    char seq[2];

    if (read(0, seq, 2) == 2 && seq[0] == '[') {
        if (seq[1] == 'D')
            move_cursor_left(cursor_pos);
        if (seq[1] == 'C')
            move_cursor_right(cursor_pos, length);
    }
}
