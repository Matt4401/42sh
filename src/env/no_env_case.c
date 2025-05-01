/*
** EPITECH PROJECT, 2025
** 42sh-thomas
** File description:
** no_env_case
*/

#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pwd.h>
#include <stdio.h>

#include "env.h"

const char *generic_vars[][2] = {
    {"NLSPATH", "/usr/share/locale/%L/LC_MESSAGES/%N."
        "cat:/usr/share/locale/%l/LC_MESSAGES/%N.cat"},
    {"HOSTTYPE", "x86_64-linux"},
    {"VENDOR", "unknown"},
    {"OSTYPE", "linux"},
    {"MACHTYPE", "x86_64"},
    {"SHLVL", "1"},
    {NULL, NULL}
};

void get_basic_info(char *hostname, char *cwd,
    const char **user, const char **group)
{
    struct passwd *pw = getpwuid(getuid());

    gethostname(hostname, MAX_HOST_NAME + 1);
    if (!getcwd(cwd, PATH_MAX)) {
        strcpy(cwd, ROOT_PATH);
    }
    *user = pw ? pw->pw_name : UNKNOWN_INFO;
    *group = pw ? pw->pw_name : UNKNOWN_INFO;
}

environment_t *build_default_env(environment_t *env_s)
{
    char hostname[MAX_HOST_NAME + 1];
    char cwd[PATH_MAX];
    const char *user = NULL;
    const char *group = NULL;

    get_basic_info(hostname, cwd, &user, &group);
    for (int i = 0; generic_vars[i][0] != NULL; i++) {
        add_env_var(env_s, generic_vars[i][0], generic_vars[i][1]);
    }
    add_env_var(env_s, "PWD", cwd);
    add_env_var(env_s, "LOGNAME", user);
    add_env_var(env_s, "USER", user);
    add_env_var(env_s, "GROUP", group);
    add_env_var(env_s, "HOST", hostname);
    add_env_var(env_s, "PATH", DEFAULT_PATH);
    env_s->nb_var = NB_DEFAULT_ENV_VAR;
    return env_s;
}
