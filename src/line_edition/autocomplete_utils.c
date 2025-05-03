/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** path_utils
*/

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "line_edition.h"

static char **split_paths(const char *path_env, int *path_count)
{
    char *path_copy = strdup(path_env);
    char **paths = NULL;
    char *token;

    if (!path_copy)
        return NULL;
    token = strtok(path_copy, ":");
    while (token) {
        paths = realloc(paths, sizeof(char *) * (*path_count + 1));
        if (!paths) {
            free(path_copy);
            return NULL;
        }
        paths[*path_count] = strdup(token);
        (*path_count)++;
        token = strtok(NULL, ":");
    }
    free(path_copy);
    return paths;
}

char **get_paths_from_env(int *path_count)
{
    char *path_env = getenv("PATH");

    *path_count = 0;
    if (!path_env)
        return NULL;
    return split_paths(path_env, path_count);
}

bool match_exists(char **matches,
    int match_count, const char *new_match)
{
    for (int i = 0; i < match_count; i++) {
        if (strcmp(matches[i], new_match) == 0)
            return true;
    }
    return false;
}

void free_autocomplete_resources(autocomplete_context_t *ctx)
{
    for (int i = 0; i < ctx->path_count; i++) {
        free(ctx->paths[i]);
        ctx->paths[i] = NULL;
    }
    free(ctx->paths);
    ctx->paths = NULL;
    for (int i = 0; i < ctx->match_count; i++) {
        free(ctx->matches[i]);
        ctx->matches[i] = NULL;
    }
    free(ctx->matches);
    ctx->matches = NULL;
    ctx->match_count = 0;
}
