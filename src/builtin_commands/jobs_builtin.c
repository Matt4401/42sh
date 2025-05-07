/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** jobs_builtin
*/

#include "background.h"
#include "builtin_commands.h"

int jobs_builtin([[maybe_unused]] char **command, [[maybe_unused]] int nb_args,
    shell_context_t *shell_context)
{
    print_jobs(shell_context->background_tasks);
    return 0;
}
