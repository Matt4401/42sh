/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** where_which
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "alias.h"
#include "builtin_commands.h"

static int check_executable_in_dir(const char *dir, const char *command,
    int stop_after_first, int *found)
{
    char full_path[MAX_PATH_LENGTH];

    snprintf(full_path, MAX_PATH_LENGTH, "%s/%s", dir, command);
    if (access(full_path, X_OK) == 0) {
        printf("%s\n", full_path);
        *found = 1;
        if (stop_after_first)
            return 1;
    }
    return 0;
}

static int check_executable(const char *command, int stop_after_first)
{
    char *path = getenv("PATH");
    int found = 0;
    char *path_copy = strdup(path);
    char *dir;

    if (!path || !path_copy)
        return 0;
    dir = strtok(path_copy, ":");
    while (dir) {
        if (check_executable_in_dir(dir, command,
            stop_after_first, &found)) {
            free(path_copy);
            return found;
        }
        dir = strtok(NULL, ":");
    }
    free(path_copy);
    return found;
}

static int check_alias_and_print(const alias_t *alias_list,
    const char *command)
{
    const char *alias_value = get_alias_value(alias_list, command);

    if (alias_value) {
        printf("%s is aliased to %s\n", command, alias_value);
        return 1;
    }
    return 0;
}

static int check_builtin_and_print(const char *command, int stop_after_first)
{
    char *message = " is a shell built-in\n";

    if (stop_after_first)
        message = ": shell built-in command.\n";
    for (int j = 0; j < NB_BUILTIN_COMMANDS; j++) {
        if (strcmp(command, builtin_commands[j].command) == 0) {
            printf("%s%s", command, message);
            return 1;
        }
    }
    return 0;
}

static void handle_not_found(const char *command,
    int stop_after_first, int *return_status)
{
    *return_status = 1;
    if (stop_after_first)
        fprintf(stderr, "%s: Command not found.\n", command);
}

static int process_command(char *command, shell_context_t *shell_context,
    int stop_after_first, int *return_status)
{
    int found = 0;

    if (shell_context->alias_list)
        found = check_alias_and_print(shell_context->alias_list, command);
    if (!found)
        found = check_builtin_and_print(command, stop_after_first);
    if (!found)
        found = check_executable(command, stop_after_first);
    if (!found)
        handle_not_found(command, stop_after_first, return_status);
    return found;
}

int generic_where_which(char **command, int nb_args,
    shell_context_t *shell_context, int stop_after_first)
{
    int return_status = 0;
    char *cmd = "where";

    if (stop_after_first)
        cmd = "which";
    if (nb_args < 2) {
        fprintf(stderr, "%s: Too few arguments.\n", cmd);
        return 1;
    }
    for (int i = 1; i < nb_args; i++) {
        if (process_command(command[i], shell_context, stop_after_first,
            &return_status) && stop_after_first)
            break;
    }
    return return_status;
}
