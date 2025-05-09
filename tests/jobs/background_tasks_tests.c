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

Test(add_background_task, max_tasks_limit, .init = redirect_all_stdout)
{
    background_task_list_t task_list = {0};
    
    for (int i = 0; i < MAX_TASKS; i++) {
        char command[20];
        sprintf(command, "task%d", i);
        add_background_task(&task_list, 10000 + i, command);
    }
    
    cr_assert_eq(task_list.task_count, MAX_TASKS, "Task count should be MAX_TASKS");
    
    add_background_task(&task_list, 99999, "one_too_many");
    
    cr_assert_eq(task_list.task_count, MAX_TASKS, "Task count should still be MAX_TASKS");
    cr_assert_stderr_eq_str("Too many background tasks\n", "Expected error message for too many tasks");
    
    for (int i = 0; i < task_list.task_count; i++) {
        free(task_list.tasks[i].command);
    }
}

Test(handle_completed_task, remove_first_task, .init = redirect_all_stdout)
{
    background_task_list_t task_list = {0};
    
    add_background_task(&task_list, 12345, "first");
    add_background_task(&task_list, 67890, "second");
    add_background_task(&task_list, 54321, "third");
    
    cr_assert_eq(task_list.task_count, 3, "Task count should be 3");
    
    handle_completed_task(&task_list, 0);
    
    cr_assert_eq(task_list.task_count, 2, "Task count should be 2 after removal");
    cr_assert_str_eq(task_list.tasks[0].command, "second", "First task should now be 'second'");
    cr_assert_eq(task_list.tasks[0].is_last, 1, "First task should have priority '+' (1)");
    cr_assert_str_eq(task_list.tasks[1].command, "third", "Second task should be 'third'");
    cr_assert_eq(task_list.tasks[1].is_last, 2, "Second task should have priority '-' (2)");
    
    for (int i = 0; i < task_list.task_count; i++) {
        free(task_list.tasks[i].command);
    }
}

Test(handle_completed_task, remove_middle_task, .init = redirect_all_stdout)
{
    background_task_list_t task_list = {0};
    
    add_background_task(&task_list, 12345, "first");
    add_background_task(&task_list, 67890, "second");
    add_background_task(&task_list, 54321, "third");
    
    cr_assert_eq(task_list.task_count, 3, "Task count should be 3");
    
    handle_completed_task(&task_list, 1);
    
    cr_assert_eq(task_list.task_count, 2, "Task count should be 2 after removal");
    cr_assert_str_eq(task_list.tasks[0].command, "first", "First task should still be 'first'");
    cr_assert_eq(task_list.tasks[0].is_last, 1, "First task should have priority '+' (1)");
    cr_assert_str_eq(task_list.tasks[1].command, "third", "Second task should be 'third'");
    cr_assert_eq(task_list.tasks[1].is_last, 2, "Second task should have priority '-' (2)");
    
    for (int i = 0; i < task_list.task_count; i++) {
        free(task_list.tasks[i].command);
    }
}

Test(handle_completed_task, remove_last_task, .init = redirect_all_stdout)
{
    background_task_list_t task_list = {0};
    
    add_background_task(&task_list, 12345, "first");
    add_background_task(&task_list, 67890, "second");
    add_background_task(&task_list, 54321, "third");
    
    cr_assert_eq(task_list.task_count, 3, "Task count should be 3");
    
    handle_completed_task(&task_list, 2);
    
    cr_assert_eq(task_list.task_count, 2, "Task count should be 2 after removal");
    cr_assert_str_eq(task_list.tasks[0].command, "first", "First task should still be 'first'");
    cr_assert_eq(task_list.tasks[0].is_last, 1, "First task should have priority '+' (1)");
    cr_assert_str_eq(task_list.tasks[1].command, "second", "Second task should still be 'second'");
    cr_assert_eq(task_list.tasks[1].is_last, 2, "Second task should have priority '-' (2)");
    
    for (int i = 0; i < task_list.task_count; i++) {
        free(task_list.tasks[i].command);
    }
}

Test(handle_completed_task, remove_all_tasks, .init = redirect_all_stdout)
{
    background_task_list_t task_list = {0};
    
    add_background_task(&task_list, 12345, "only_task");
    
    cr_assert_eq(task_list.task_count, 1, "Task count should be 1");
    
    handle_completed_task(&task_list, 0);
    
    cr_assert_eq(task_list.task_count, 0, "Task count should be 0 after removal");
}
