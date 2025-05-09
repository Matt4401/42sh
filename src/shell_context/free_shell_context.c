/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** free shell context
*/

#include <stdlib.h>

#include "shell_context.h"

void free_alias_list(alias_t *alias_list)
{
    alias_t *current = alias_list;
    alias_t *next;

    while (current != NULL) {
        next = current->next;
        free(current->name);
        free(current->value);
        free(current);
        current = next;
    }
}

void free_background_tasks(background_task_list_t *task_list)
{
    if (task_list == NULL)
        return;
    for (int i = 0; i < task_list->task_count; i++)
        free(task_list->tasks[i].command);
    free(task_list);
}

void free_shell_context(shell_context_t *shell_context)
{
    if (shell_context == NULL)
        return;
    free_env(shell_context->env);
    free_history(shell_context->history);
    free_alias_list(shell_context->alias_list);
    free_background_tasks(shell_context->background_tasks);
    free(shell_context);
}
