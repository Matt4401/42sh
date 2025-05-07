/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** substitution header
*/

#ifndef GLOBBINGS_H
    #define GLOBBINGS_H
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <stdbool.h>
    #include <glob.h>

typedef struct globbing_s {
    char **result;
    int index;
    char **args;
    bool show_error;
} globbing_t;

char **handle_globbings(const char *pattern, const char *command,
    bool show_error);
void free_result_array(char **result, int i);
char **expand_globbing(const char *token, const char *command,
    bool show_error);
char **substitute_globbings_in_args(char **args, bool show_error);

#endif // SUBTITUTION_H
