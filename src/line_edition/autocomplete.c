/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** autocomplete
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <dirent.h>

#include "line_edition.h"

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

static void add_new_match(autocomplete_context_t *ctx, const char *entry_name)
{
    char **new_matches = realloc(ctx->matches,
        sizeof(char *) * (ctx->match_count + 1));

    if (!new_matches)
        return;
    ctx->matches = new_matches;
    ctx->matches[ctx->match_count] = strdup(entry_name);
    if (!ctx->matches[ctx->match_count])
        return;
    ctx->match_count++;
}

static void add_match_if_valid(autocomplete_context_t *ctx,
    const char *current_word, const char *entry_name)
{
    const char *adjusted_word = current_word;

    if (strncmp(current_word, "./", 2) == 0)
        adjusted_word = current_word + 2;
    if (strncmp(entry_name, adjusted_word, strlen(adjusted_word)) == 0) {
        if (!match_exists(ctx->matches, ctx->match_count, entry_name)) {
            add_new_match(ctx, entry_name);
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

static void extract_path_and_prefix(const char *word, char *path, char *prefix)
{
    const char *last_slash = strrchr(word, '/');
    size_t path_length;

    if (last_slash) {
        path_length = last_slash - word + 1;
        strncpy(path, word, path_length);
        path[path_length] = '\0';
        strcpy(prefix, last_slash + 1);
    } else {
        if (strncmp(word, "./", 2) == 0) {
            strcpy(path, ".");
            strcpy(prefix, word + 2);
        } else {
            strcpy(path, ".");
            strcpy(prefix, word);
        }
    }
}

static void find_file_matches(const char *path,
    const char *prefix, autocomplete_context_t *ctx)
{
    struct dirent *entry;
    DIR *dir = opendir(path);

    if (!dir)
        return;
    entry = readdir(dir);
    while (entry != NULL) {
        if (strncmp(entry->d_name, prefix, strlen(prefix)) == 0) {
            add_match_if_valid(ctx, prefix, entry->d_name);
        }
        entry = readdir(dir);
    }
    closedir(dir);
}

static void process_word_with_slash(autocomplete_context_t *ctx,
    char *current_word, int word_start)
{
    char path[MAX_CURRENT_WORD_LENGTH] = {0};
    char prefix[MAX_CURRENT_WORD_LENGTH] = {0};

    extract_path_and_prefix(current_word, path, prefix);
    find_file_matches(path, prefix, ctx);
    if (ctx->match_count == 1)
        handle_single_match(ctx, ctx->matches[0], word_start);
    else if (ctx->match_count > 1)
        handle_multiple_matches(ctx);
}

static void process_word_without_slash(autocomplete_context_t *ctx,
    char *current_word, int word_start)
{
    find_matches_in_paths(ctx, current_word);
    if (ctx->match_count == 1)
        handle_single_match(ctx, ctx->matches[0], word_start);
    else if (ctx->match_count > 1)
        handle_multiple_matches(ctx);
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
    if (strchr(current_word, '/') != NULL) {
        process_word_with_slash(ctx, current_word, word_start);
    } else {
        process_word_without_slash(ctx, current_word, word_start);
    }
    free_autocomplete_resources(ctx);
    *ctx->last_was_tab = false;
}
