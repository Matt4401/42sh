/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** get exit status
*/

#include <stdlib.h>

int get_exit_status(const int status)
{
    if (WIFEXITED(status))
        return WEXITSTATUS(status);
    if (WIFSIGNALED(status))
        return WTERMSIG(status) + 128;
    return -1;
}
