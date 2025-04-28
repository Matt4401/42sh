/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** process_input
*/

#include <stdbool.h>
#include <unistd.h>
#include <termios.h>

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

void process_input(char *input, int *length, int *cursor_pos)
{
    char c;

    while (read(0, &c, 1) == 1) {
        if (handle_newline(input, length, c))
            break;
        if (c == 127)
            delete_character(input, length, cursor_pos);
        if (c == 27)
            handle_escape_sequence(cursor_pos, *length);
        if (c >= 32 && c <= 126)
            handle_printable_character(input, length, cursor_pos, c);
    }
}
