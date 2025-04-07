/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** handle child signal
*/

#include <stdlib.h>
#include <sys/wait.h>

#include "my.h"
#include "signal_messages.h"

void handle_child_signal(const int status)
{
    int sig;

    if (!WIFSIGNALED(status))
        return;
    sig = WTERMSIG(status);
    my_putstr_error(get_signal_message(sig));
    if (WCOREDUMP(status))
        my_putstr_error(" (core dumped)\n");
    else
        my_putstr_error("\n");
}
