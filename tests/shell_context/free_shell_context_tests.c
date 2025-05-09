/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** free_shell_context_tests
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "shell_context.h"
#include "alias.h"

static void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(free_shell_context, test_free_null_context, .init = redirect_all_std)
{
    shell_context_t *context = NULL;
    
    free_shell_context(context);
    cr_assert(true);
}

Test(free_shell_context, test_free_empty_context, .init = redirect_all_std)
{
    shell_context_t *context = malloc(sizeof(shell_context_t));
    context->background_tasks = NULL;
    context->env = NULL;
    context->history = NULL;
    context->alias_list = NULL;
    
    free_shell_context(context);
    cr_assert(true);
}

Test(free_shell_context, test_free_complete_context, .init = redirect_all_std)
{
    char *envp[] = {"PATH=/usr/bin", "HOME=/home/user", NULL};
    shell_context_t *context = create_shell_context(envp);
    
    background_task_t *task = &context->background_tasks->tasks[0];
    task->command = strdup("test command");
    task->pid = 1234;
    context->background_tasks->task_count = 1;
    
    free_shell_context(context);
    cr_assert(true);
}
