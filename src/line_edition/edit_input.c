/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** edit_line
*/

#include "line_edition.h"
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include <termios.h>

void delete_character(char *input, int *length, int *cursor_pos)
{
    if (*cursor_pos == 0)
        return;
    memmove(&input[*cursor_pos - 1],
        &input[*cursor_pos], *length - *cursor_pos);
    (*length)--;
    (*cursor_pos)--;
    write(1, "\b", 1);
    write(1, &input[*cursor_pos], *length - *cursor_pos);
    write(1, " ", 1);
    for (int i = 0; i < (*length - *cursor_pos + 1); i++)
        write(1, MOVE_CURSOR_LEFT, 3);
}

void delete_character_at_cursor(char *input, int *length, int *cursor_pos)
{
    if (*cursor_pos >= *length)
        return;
    memmove(&input[*cursor_pos],
        &input[*cursor_pos + 1], *length - *cursor_pos - 1);
    (*length)--;
    input[*length] = '\0';
    write(1, &input[*cursor_pos], *length - *cursor_pos);
    write(1, " ", 1);
    for (int i = 0; i < (*length - *cursor_pos + 1); i++)
        write(1, MOVE_CURSOR_LEFT, 3);
}

void insert_character(char *input, int *length, int *cursor_pos, char c)
{
    memmove(&input[*cursor_pos + 1],
        &input[*cursor_pos], *length - *cursor_pos);
    input[*cursor_pos] = c;
    (*length)++;
    (*cursor_pos)++;
    write(1, &input[*cursor_pos - 1], *length - *cursor_pos + 1);
    for (int i = 0; i < (*length - *cursor_pos); i++)
        write(1, MOVE_CURSOR_LEFT, 3);
}
