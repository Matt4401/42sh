/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** autocomplete_display
*/

#include <unistd.h>
#include <string.h>
#include <sys/ioctl.h>

static void print_matches_with_padding(char **matches,
    int match_count, int columns_per_row, int column_width)
{
    int current_column = 0;
    int padding = 0;

    for (int i = 0; i < match_count; i++) {
        write(1, matches[i], strlen(matches[i]));
        padding = column_width - strlen(matches[i]);
        for (int j = 0; j < padding; j++)
            write(1, " ", 1);
        current_column++;
        if (current_column == columns_per_row) {
            write(1, "\n", 1);
            current_column = 0;
        }
    }
    if (current_column != 0)
        write(1, "\n", 1);
}

static int calculate_max_match_length(char **matches, int match_count)
{
    int max_length = 0;
    int length;

    for (int i = 0; i < match_count; i++) {
        length = strlen(matches[i]);
        if (length > max_length)
            max_length = length;
    }
    return max_length;
}

void print_suggestions_in_columns(char **matches, int match_count)
{
    struct winsize w;
    int columns_per_row;
    int column_width;

    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    column_width = calculate_max_match_length(matches, match_count) + 2;
    columns_per_row = w.ws_col / column_width;
    if (columns_per_row == 0)
        columns_per_row = 1;
    print_matches_with_padding(matches, match_count,
        columns_per_row, column_width);
}