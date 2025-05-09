/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** prompt
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pwd.h>
#include <limits.h>

#include "shell_loop.h"
#include "env.h"

static void format_cwd(char *cwd, const char *home_dir)
{
    char temp[PATH_MAX];

    if (home_dir && strncmp(cwd, home_dir, strlen(home_dir)) == 0) {
        snprintf(temp, sizeof(temp), "~%s", cwd + strlen(home_dir));
        strcpy(cwd, temp);
    }
}

static void display_prompt(const char *username,
    const char *hostname, const char *cwd)
{
    if (isatty(0)) {
        printf("%s42sh%s - %s%s@%s%s:%s%s%s%s ", YELLOW, RESET, GREEN,
            username, hostname, RESET, BLUE, cwd,
            RESET, (getuid() == 0) ? "#" : "$>");
        fflush(stdout);
    }
}

void generate_command_prompt(void)
{
    char hostname[MAX_HOST_NAME + 1];
    char cwd[PATH_MAX];
    struct passwd *pw = getpwuid(getuid());
    char *username = pw ? pw->pw_name : "unknown";
    char *home_dir = pw ? pw->pw_dir : NULL;

    if (gethostname(hostname, sizeof(hostname)) != 0)
        strcpy(hostname, "unknown");
    if (getcwd(cwd, sizeof(cwd)) == NULL)
        strcpy(cwd, "unknown");
    format_cwd(cwd, home_dir);
    display_prompt(username, hostname, cwd);
}
