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

void print_prompt(void)
{
    char hostname[HOST_NAME_MAX + 1];
    char cwd[PATH_MAX];
    struct passwd *pw = getpwuid(getuid());
    char *username = pw ? pw->pw_name : "unknown";
    char *home_dir = pw ? pw->pw_dir : NULL;

    if (gethostname(hostname, sizeof(hostname)) != 0)
        strcpy(hostname, "unknown");
    if (getcwd(cwd, sizeof(cwd)) == NULL)
        strcpy(cwd, "unknown");
    if (home_dir && strncmp(cwd, home_dir, strlen(home_dir)) == 0) {
        char temp[PATH_MAX];
        snprintf(temp, sizeof(temp), "~%s", cwd + strlen(home_dir));
        strcpy(cwd, temp);
    }
    if (isatty(0)) {
        printf("%s42sh%s - %s%s@%s%s:%s%s%s%s ", YELLOW, RESET, GREEN, username, hostname, RESET, BLUE, cwd, RESET, (getuid() == 0) ? "#" : "$>");
        fflush(stdout);
    }
}
