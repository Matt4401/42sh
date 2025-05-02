/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** autocomplete
*/

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <string.h>
#include <dirent.h>
#include <sys/ioctl.h>

#include "line_edition.h"

static void print_matches_with_padding(char **matches,
    int match_count, int columns_per_row)
{
    int current_column = 0;
    const int column_width = COLUMN_WIDTH;
    int padding;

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

static void print_suggestions_in_columns(char **matches, int match_count)
{
    struct winsize w;
    int columns_per_row;

    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    columns_per_row = w.ws_col / COLUMN_WIDTH;
    if (columns_per_row == 0)
        columns_per_row = 1;
    print_matches_with_padding(matches, match_count, columns_per_row);
}

static bool match_exists(char **matches,
    int match_count, const char *new_match)
{
    for (int i = 0; i < match_count; i++) {
        if (strcmp(matches[i], new_match) == 0)
            return true;
    }
    return false;
}

static void free_autocomplete_resources(autocomplete_context_t *ctx)
{
    for (int i = 0; i < ctx->path_count; i++)
        free(ctx->paths[i]);
    free(ctx->paths);
    for (int i = 0; i < ctx->match_count; i++)
        free(ctx->matches[i]);
    free(ctx->matches);
}

static void extract_current_word(char *input, int cursor_pos,
    char *current_word, int *word_start)
{
    *word_start = cursor_pos - 1;
    while (*word_start >= 0 && input[*word_start] != ' ' &&
        input[*word_start] != '\t')
        (*word_start)--;
    (*word_start)++;
    strncpy(current_word, &input[*word_start], cursor_pos - *word_start);
}

static void add_match_if_valid(autocomplete_context_t *ctx,
    const char *current_word, const char *entry_name)
{
    if (strncmp(entry_name, current_word, strlen(current_word)) == 0) {
        if (!match_exists(ctx->matches, ctx->match_count, entry_name)) {
            ctx->matches = realloc(ctx->matches,
                sizeof(char *) * (ctx->match_count + 1));
            ctx->matches[ctx->match_count] = strdup(entry_name);
            ctx->match_count++;
        }
    }
}

static void find_matches_in_paths(autocomplete_context_t *ctx,
    char *current_word)
{
    struct dirent *entry;
    DIR *dir;

    ctx->matches = NULL;
    ctx->match_count = 0;
    for (int i = 0; i < ctx->path_count; i++) {
        dir = opendir(ctx->paths[i]);
        if (!dir)
            continue;
        entry = readdir(dir);
        while (entry != NULL) {
            add_match_if_valid(ctx, current_word, entry->d_name);
            entry = readdir(dir);
        }
        closedir(dir);
    }
}

static void handle_single_match(autocomplete_context_t *ctx,
    char *match, int word_start)
{
    int match_length = strlen(match);
    int current_word_length = *ctx->cursor_pos - word_start;

    strncpy(&ctx->input[*ctx->cursor_pos],
        &match[current_word_length], match_length - current_word_length);
    *ctx->length += match_length - current_word_length;
    *ctx->cursor_pos += match_length - current_word_length;
    ctx->input[*ctx->length] = '\0';
    write(1, &match[current_word_length], match_length - current_word_length);
}

static void handle_multiple_matches(autocomplete_context_t *ctx)
{
    char response;

    if (ctx->match_count >= 100) {
        printf("\n%d matches found. Display all ? (y/n)", ctx->match_count);
        fflush(stdout);
        if (read(STDIN_FILENO, &response, 1) != 1 ||
            (response != 'y' && response != 'Y')) {
            write(1, "\n", 1);
            return;
        }
    }
    write(1, "\n", 1);
    print_suggestions_in_columns(ctx->matches, ctx->match_count);
    write(1, "$> ", 3);
    write(1, ctx->input, *ctx->length);
    for (int i = *ctx->length; i > *ctx->cursor_pos; i--)
        write(1, "\b", 1);
}

void autocomplete(autocomplete_context_t *ctx)
{
    char current_word[MAX_CURRENT_WORD_LENGTH] = {0};
    int word_start;

    ctx->paths = get_paths_from_env(&ctx->path_count);
    if (!ctx->paths)
        return;
    extract_current_word(ctx->input,
        *ctx->cursor_pos, current_word, &word_start);
    find_matches_in_paths(ctx, current_word);
    if (ctx->match_count == 1)
        handle_single_match(ctx, ctx->matches[0], word_start);
    else if (ctx->match_count > 1)
        handle_multiple_matches(ctx);
    free_autocomplete_resources(ctx);
    *ctx->last_was_tab = false;
}
