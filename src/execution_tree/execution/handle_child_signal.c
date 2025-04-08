/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** handle child signal
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

#include "signal_messages.h"

void handle_child_signal(const int status)
{
    int sig;

    if (!WIFSIGNALED(status))
        return;
    sig = WTERMSIG(status);
    fprintf(stderr, "%s", get_signal_message(sig));
    if (WCOREDUMP(status))
        fprintf(stderr, " (core dumped)\n");
    else
        fprintf(stderr, "\n");
}
