/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** background_tasks
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "background.h"
#include <sys/wait.h>
#include <unistd.h>

static void redirect_all_stdout(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(add_background_task, add_single_task, .init = redirect_all_stdout)
{
    background_task_list_t task_list = {0};
    pid_t pid = 12345;
    const char *command = "ls -l";

    add_background_task(&task_list, pid, command);

    cr_assert_eq(task_list.task_count, 1);
    cr_assert_eq(task_list.tasks[0].pid, pid);
    cr_assert_str_eq(task_list.tasks[0].command, command);
    cr_assert_eq(task_list.tasks[0].is_last, 1);
}

Test(add_background_task, add_multiple_tasks, .init = redirect_all_stdout)
{
    background_task_list_t task_list = {0};
    add_background_task(&task_list, 12345, "ls -l");
    add_background_task(&task_list, 67890, "pwd");

    cr_assert_eq(task_list.task_count, 2);
    cr_assert_eq(task_list.tasks[0].is_last, 1);
    cr_assert_eq(task_list.tasks[1].is_last, 2);
}
