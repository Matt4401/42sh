/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** fg_builtin
*/

#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
#include "background.h"
#include "builtin_commands.h"

static int get_current_task_index(background_task_list_t *task_list)
{
    for (int i = 0; i < task_list->task_count; i++) {
        if (task_list->tasks[i].is_last == 1)
            return i;
    }
    return -1;
}

static int handle_no_jobs(background_task_list_t *task_list)
{
    if (task_list->task_count == 0) {
        fprintf(stderr, "No job control in this shell.\n");
        return 1;
    }
    return 0;
}

static int wait_for_task(background_task_t *task,
    background_task_list_t *task_list, int task_index)
{
    int status;

    printf("%s\n", task->command);
    if (waitpid(task->pid, &status, 0) == -1) {
        perror("waitpid");
        return 1;
    }
    handle_completed_task(task_list, task_index);
    return 0;
}

int fg_builtin([[maybe_unused]] char **command, [[maybe_unused]] int nb_args,
    shell_context_t *shell_context)
{
    background_task_list_t *task_list = shell_context->background_tasks;
    int current_task_index;
    background_task_t *task;

    if (handle_no_jobs(task_list))
        return 1;
    current_task_index = get_current_task_index(task_list);
    if (current_task_index == -1) {
        fprintf(stderr, "fg: no current job\n");
        return 1;
    }
    task = &task_list->tasks[current_task_index];
    if (task->status == TASK_STOPPED) {
        if (kill(task->pid, SIGCONT) == -1) {
            perror("kill");
            return 1;
        }
        task->status = TASK_RUNNING;
    }
    return wait_for_task(task, task_list, current_task_index);
}
