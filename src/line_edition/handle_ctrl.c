/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** handle_ctrl
*/

#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#include "line_edition.h"
#include "shell_loop.h"

void handle_ctrl_d(char *input, int *length, int *cursor_pos)
{
    if (*length > 0) {
        delete_character(input, length, cursor_pos);
    } else {
        write(1, "exit\n", 5);
        exit(0);
    }
}

void handle_ctrl_k(char *input, int *length, int *cursor_pos)
{
    if (*cursor_pos < *length) {
        input[*cursor_pos] = '\0';
        *length = *cursor_pos;
        write(1, CLEAR_LINE_END, 3);
    }
}

void handle_ctrl_u(char *input, int *length, int *cursor_pos)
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

void handle_ctrl_w(char *input, int *length, int *cursor_pos)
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
