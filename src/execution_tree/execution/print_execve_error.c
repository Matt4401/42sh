/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** print execve error
*/

#include <errno.h>
#include <string.h>

#include "my.h"

void print_execve_error(const char *executable_path)
{
    if (errno == ENOEXEC) {
        my_perror(executable_path, strerror(errno), false);
        my_putstr_error(" Binary file not executable.\n");
    } else
        my_perror(executable_path, strerror(errno), true);
}
