/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** path_utils
*/

#include <stdlib.h>
#include <string.h>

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
