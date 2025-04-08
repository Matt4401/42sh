/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** check env var syntax
*/

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <unistd.h>

static bool is_valid_env_char(const char c)
{
    return isalnum(c) || c == '_' || c == '.';
}

bool check_env_var_syntax(const char *var)
{
    if (var == NULL)
        return false;
    if (!isalpha(var[0]) && var[0] != '_') {
        fprintf(stderr, "setenv: Variable name must begin with a letter.\n");
        return false;
    }
    for (int i = 0; var[i] != '\0'; i++) {
        if (!is_valid_env_char(var[i])) {
            fprintf(stderr, "setenv: Variable name must contain alphanumeric "
                "characters.\n");
            return false;
        }
    }
    return true;
}
