/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** create shell context
*/

#include <stdlib.h>

#include "shell_context.h"

shell_context_t *create_shell_context(char **envp)
{
    shell_context_t *shell_context = malloc(sizeof(shell_context_t));

    if (shell_context == NULL)
        return NULL;
    shell_context->background_tasks = malloc(sizeof(background_task_list_t));
    if (shell_context->background_tasks == NULL) {
        free(shell_context);
        return NULL;
    }
    shell_context->background_tasks->task_count = 0;
    for (int i = 0; i < MAX_TASKS; i++) {
        shell_context->background_tasks->tasks[i].command = NULL;
        shell_context->background_tasks->tasks[i].pid = -1;
        shell_context->background_tasks->tasks[i].status = 0;
        shell_context->background_tasks->tasks[i].is_last = 0;
    }
    shell_context->background_tasks->tasks[0].is_last = 1;
    shell_context->env = get_env_as_ll(envp);
    shell_context->history = create_history();
    shell_context->alias_list = NULL;
    shell_context->last_exit_status = 0;
    return shell_context;
}
