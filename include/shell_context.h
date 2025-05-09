/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** shell context header
*/


#ifndef SHELL_CONTEXT_H
    #define SHELL_CONTEXT_H

    #include "env.h"
    #include "history.h"
    #include "alias.h"
    #include "background.h"

typedef struct {
    environment_t *env;
    history_t *history;
    alias_t *alias_list;
    background_task_list_t *background_tasks;
    int last_exit_status;
    bool has_exited;
} shell_context_t;

shell_context_t *create_shell_context(char **envp);
void free_shell_context(shell_context_t *shell_context);

#endif //SHELL_CONTEXT_H
