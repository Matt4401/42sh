/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** change dir
*/

#include <builtin_commands.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "env.h"
#include "shell_context.h"

static int change_dir(char *target_dir)
{
    if (chdir(target_dir) == -1) {
        fprintf(stderr, "%s: %s.\n", target_dir, strerror(errno));
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

static char *get_target_file(char **command, int nb_args, char *old_pwd,
    const environment_t *envp)
{
    env_var_t *home_dir;

    if (nb_args == 1) {
        home_dir = get_env_var(envp, HOME_ENV_VAR);
        if (home_dir == NULL) {
            fprintf(stderr, "No home directory.\n");
            return NULL;
        }
        return home_dir->value;
    }
    if (strcmp(command[1], "-") == 0)
        return old_pwd;
    return command[1];
}

int my_cd(char **command, const int nb_args, shell_context_t *shell_context)
{
    static char old_pwd[MAX_PATH_LENGTH];
    char tmp[MAX_PATH_LENGTH];
    char *target_file;

    if (command == NULL || shell_context->env == NULL || shell_context->history == NULL)
        return EXIT_FAILURE;
    if (nb_args > 2) {
        fprintf(stderr, "cd: Too many arguments.\n");
        return EXIT_FAILURE;
    }
    getcwd(tmp, sizeof(old_pwd));
    target_file = get_target_file(command, nb_args, old_pwd, shell_context->env);
    if (target_file == NULL)
        return EXIT_FAILURE;
    if (change_dir(target_file) == EXIT_SUCCESS) {
        strcpy(old_pwd, tmp);
        return EXIT_SUCCESS;
    }
    return EXIT_FAILURE;
}
