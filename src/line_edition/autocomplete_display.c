/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** autocomplete_display
*/

#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/ioctl.h>

#include "line_edition.h"
#include "shell_loop.h"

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

static void print_suggestions_in_columns(char **matches, int match_count)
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

static int count_chars_since_last_slash(const char *str)
{
    const char *last_slash = strrchr(str, '/');

    if (!last_slash)
        return 0;
    return strlen(last_slash + 1);
}

static void complete_with_slash(autocomplete_context_t *ctx,
    char *match, int word_start, int match_length)
{
    const char *remaining_match;
    int prefix_length = count_chars_since_last_slash(&ctx->input[word_start]);

    remaining_match = &match[prefix_length];
    strncpy(&ctx->input[*ctx->cursor_pos],
            remaining_match, match_length - prefix_length);
    *ctx->length += match_length - prefix_length;
    *ctx->cursor_pos += match_length - prefix_length;
    ctx->input[*ctx->length] = '\0';
    write(1, remaining_match, match_length - prefix_length);
}

static void complete_without_slash(autocomplete_context_t *ctx,
    char *match, int word_start, int match_length)
{
    const char *remaining_match;
    int current_word_length = *ctx->cursor_pos - word_start;

    remaining_match = &match[current_word_length];
    strncpy(&ctx->input[*ctx->cursor_pos],
            remaining_match, match_length - current_word_length);
    *ctx->length += match_length - current_word_length;
    *ctx->cursor_pos += match_length - current_word_length;
    ctx->input[*ctx->length] = '\0';
    write(1, remaining_match, match_length - current_word_length);
}

void handle_single_match(autocomplete_context_t *ctx,
    char *match, int word_start)
{
    int match_length = strlen(match);

    if (strchr(&ctx->input[word_start], '/') != NULL) {
        complete_with_slash(ctx, match, word_start, match_length);
    } else {
        complete_without_slash(ctx, match, word_start, match_length);
    }
}

void handle_multiple_matches(autocomplete_context_t *ctx)
{
    char response;

    if (ctx->match_count >= 100) {
        printf("\n%d matches found. Display all ? (y/n)", ctx->match_count);
        fflush(stdout);
        if (read(STDIN_FILENO, &response, 1) != 1 ||
            (response != 'y' && response != 'Y')) {
            write(1, "\n", 1);
            generate_command_prompt();
            write(1, ctx->input, *ctx->length);
            return;
        }
    }
    write(1, "\n", 1);
    print_suggestions_in_columns(ctx->matches, ctx->match_count);
    generate_command_prompt();
    write(1, ctx->input, *ctx->length);
    for (int i = *ctx->length; i > *ctx->cursor_pos; i--)
        write(1, "\b", 1);
}
