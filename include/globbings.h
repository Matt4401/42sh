/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** substitution header
*/

#ifndef SUBTITUTION_H
    #define SUBTITUTION_H
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <glob.h>

char **handle_globbings(const char *pattern, const char *command);
char **expand_globbing(const char *token, const char *command);

#endif // SUBTITUTION_H
