/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** main
*/

#include <signal.h>

#include "shell_context.h"
#include "shell_loop.h"

int main([[maybe_unused]] int argc, [[maybe_unused]] char **argv, char **envp)
{
    shell_context_t *shell_context = create_shell_context(envp);
    const int last_exit_status = shell_loop(shell_context);

    free_shell_context(shell_context);
    return last_exit_status;
}
