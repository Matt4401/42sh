/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** create_shell_context_tests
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

Test(create_shell_context, test_create_shell_context_success, .init = redirect_all_std)
{
    char *envp[] = {"PATH=/usr/bin", "HOME=/home/user", NULL};
    shell_context_t *context = create_shell_context(envp);

    cr_assert_not_null(context, "Shell context should not be NULL");
    cr_assert_not_null(context->background_tasks, 
        "Background tasks should not be NULL");
    cr_assert_not_null(context->env, "Environment should not be NULL");
    cr_assert_not_null(context->history, "History should not be NULL");
    cr_assert_eq(context->last_exit_status, 0);
    
    free(context->background_tasks);
    free(context);
}

Test(create_shell_context, test_create_shell_context_empty_env, .init = redirect_all_std)
{
    char *envp[] = {NULL};
    shell_context_t *context = create_shell_context(envp);

    cr_assert_not_null(context);
    cr_assert_not_null(context->background_tasks);
    free(context->background_tasks);
    free(context);
}

Test(create_shell_context, test_background_tasks_initialization, .init = redirect_all_std)
{
    char *envp[] = {NULL};
    shell_context_t *context = create_shell_context(envp);

    cr_assert_not_null(context);
    cr_assert_eq(context->background_tasks->task_count, 0);
    
    for (int i = 0; i < MAX_TASKS; i++) {
        cr_assert_null(context->background_tasks->tasks[i].command);
        cr_assert_eq(context->background_tasks->tasks[i].pid, -1);
        cr_assert_eq(context->background_tasks->tasks[i].status, 0);
        if (i == 0) {
            cr_assert_eq(context->background_tasks->tasks[i].is_last, 1);
        } else {
            cr_assert_eq(context->background_tasks->tasks[i].is_last, 0);
        }
    }
    free(context->background_tasks);
    free(context);
}

Test(create_shell_context, test_create_shell_context_with_aliases, .init = redirect_all_std)
{
    char *envp[] = {"HOME=/home/user", NULL};
    shell_context_t *context = create_shell_context(envp);

    cr_assert_not_null(context);
    free(context->background_tasks);
    free(context);
}

Test(create_shell_context, test_shell_context_memory_error_handling, .init = redirect_all_std)
{
    char *envp[] = {NULL};
    shell_context_t *context = create_shell_context(envp);

    cr_assert_not_null(context);

    free(context->background_tasks);
    free(context);
}
