/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** where_builtin
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "alias.h"
#include "builtin_commands.h"

static void check_alias(const alias_t *alias_list, const char *command)
{
    const char *alias_value = get_alias_value(alias_list, command);
    if (alias_value)
        printf("%s is aliased to %s\n", command, alias_value);
}

static void check_builtin(const char *command)
{
    for (int i = 0; i < NB_BUILTIN_COMMANDS; i++) {
        if (strcmp(command, builtin_commands[i].command) == 0) {
            printf("%s is a shell built-in\n", command);
            return;
        }
    }
}

static void check_executable(const char *command)
{
    char *path = getenv("PATH");
    if (!path)
        return;

    char *path_copy = strdup(path);
    char *dir = strtok(path_copy, ":");
    char full_path[1024];

    while (dir) {
        snprintf(full_path, sizeof(full_path), "%s/%s", dir, command);
        if (access(full_path, X_OK) == 0)
            printf("%s\n", full_path);
        dir = strtok(NULL, ":");
    }
    free(path_copy);
}

int where_builtin(char **command, int nb_args, shell_context_t *shell_context)
{
    int return_status = 0;

    if (nb_args < 2) {
        fprintf(stderr, "where: Too few arguments.\n");
        return 1;
    }
    for (int i = 1; i < nb_args; i++) {
        int found = 0;
        if (shell_context->alias_list && get_alias_value(shell_context->alias_list, command[i])) {
            check_alias(shell_context->alias_list, command[i]);
            found = 1;
        }
        for (int j = 0; j < NB_BUILTIN_COMMANDS; j++) {
            if (strcmp(command[i], builtin_commands[j].command) == 0) {
                check_builtin(command[i]);
                found = 1;
                break;
            }
        }
        char *path = getenv("PATH");
        if (path) {
            char *path_copy = strdup(path);
            char *dir = strtok(path_copy, ":");
            char full_path[1024];

            while (dir) {
                snprintf(full_path, sizeof(full_path), "%s/%s", dir, command[i]);
                if (access(full_path, X_OK) == 0) {
                    printf("%s\n", full_path);
                    found = 1;
                }
                dir = strtok(NULL, ":");
            }
            free(path_copy);
        }
        if (!found)
            return_status = 1;
    }
    return return_status;
}