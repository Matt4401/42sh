/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Path utilities for globbing
*/
#include <string.h>
#include <stdlib.h>
#include "globbings.h"

void extract_path_and_pattern(const char *pattern, char *dir_path_out,
    const char **file_pattern_out)
{
    const char *last_slash = strrchr(pattern, '/');

    if (last_slash != NULL) {
        *file_pattern_out = last_slash + 1;
        if (last_slash > pattern) {
            strncpy(dir_path_out, pattern, last_slash - pattern);
            dir_path_out[last_slash - pattern] = '\0';
        } else {
            strcpy(dir_path_out, "/");
        }
    } else {
        *file_pattern_out = pattern;
        strcpy(dir_path_out, ".");
    }
}

char *create_full_path(const char *path, const char *filename)
{
    char *full_path;

    if (strcmp(path, ".") == 0) {
        return strdup(filename);
    }
    full_path = malloc(strlen(path) + strlen(filename) + 2);
    if (full_path == NULL)
        return NULL;
    strcpy(full_path, path);
    strcat(full_path, "/");
    strcat(full_path, filename);
    return full_path;
}
