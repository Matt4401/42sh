/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** fg_tests
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <unistd.h>
#include <sys/wait.h>
#include "builtin_commands.h"
#include "background.h"

void setup_shell_context(shell_context_t *shell_context, background_task_list_t *task_list, background_task_t *tasks, int task_count)
{
    memcpy(task_list->tasks, tasks, task_count * sizeof(background_task_t));
    task_list->task_count = task_count;
    shell_context->background_tasks = task_list;
}

Test(fg_builtin, no_jobs)
{
    shell_context_t shell_context;
    background_task_list_t task_list = {0};

    setup_shell_context(&shell_context, &task_list, NULL, 0);

    cr_redirect_stderr();
    int result = fg_builtin(NULL, 0, &shell_context);
    cr_assert_eq(result, 1);
    cr_assert_stderr_eq_str("No job control in this shell.\n");
}

Test(fg_builtin, no_current_job)
{
    shell_context_t shell_context;
    background_task_t tasks[1] = {{.is_last = 0}};
    background_task_list_t task_list;

    setup_shell_context(&shell_context, &task_list, tasks, 1);

    cr_redirect_stderr();
    int result = fg_builtin(NULL, 0, &shell_context);
    cr_assert_eq(result, 1);
    cr_assert_stderr_eq_str("fg: no current job\n");
}
