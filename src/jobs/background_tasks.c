/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** background_tasks
*/

#include "background.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>

static void initialize_new_task(background_task_t *new_task,
    pid_t pid, const char *command)
{
    new_task->pid = pid;
    new_task->command = strdup(command);
    if (!new_task->command) {
        perror("strdup");
        return;
    }
    new_task->status = 0;
    new_task->is_last = 0;
}

static void update_task_priorities(background_task_list_t *task_list)
{
    for (int i = 0; i < task_list->task_count; i++)
        task_list->tasks[i].is_last = 0;
    task_list->tasks[0].is_last = 1;
    if (task_list->task_count > 1)
        task_list->tasks[1].is_last = 2;
}

void add_background_task(background_task_list_t *task_list,
    pid_t pid, const char *command)
{
    background_task_t *new_task;

    if (task_list->task_count >= MAX_TASKS) {
        fprintf(stderr, "Too many background tasks\n");
        return;
    }
    new_task = &task_list->tasks[task_list->task_count];
    initialize_new_task(new_task, pid, command);
    if (!new_task->command)
        return;
    task_list->task_count++;
    if (task_list->task_count == 1) {
        task_list->tasks[0].is_last = 1;
    } else {
        update_task_priorities(task_list);
    }
    printf("[%d] %d\n", task_list->task_count, pid);
}

void handle_completed_task(background_task_list_t *task_list, int index)
{
    printf("[%d]\tDone\t\t%s\n", index + 1, task_list->tasks[index].command);
    free(task_list->tasks[index].command);
    for (int j = index; j < task_list->task_count - 1; j++) {
        task_list->tasks[j] = task_list->tasks[j + 1];
    }
    task_list->task_count--;
    if (task_list->task_count > 0) {
        for (int i = 0; i < task_list->task_count; i++) {
            task_list->tasks[i].is_last = 0;
        }
        task_list->tasks[0].is_last = 1;
        if (task_list->task_count > 1) {
            task_list->tasks[1].is_last = 2;
        }
    }
}

static void process_task_status(background_task_list_t *task_list, int i)
{
    int status;
    pid_t result;

    if (task_list->tasks[i].status == TASK_RUNNING) {
        result = waitpid(task_list->tasks[i].pid, &status, WUNTRACED | WNOHANG);
        if (result > 0) {
            if (WIFEXITED(status) || WIFSIGNALED(status)) {
                task_list->tasks[i].status = TASK_DONE;
                handle_completed_task(task_list, i);
            } else if (WIFSTOPPED(status)) {
                task_list->tasks[i].status = TASK_STOPPED;
                printf("[%d]\tStopped\t\t%s\n", i + 1, task_list->tasks[i].command);
            }
        } else if (result == -1) {
            perror("waitpid");
        }
    }
}

void check_background_tasks(background_task_list_t *task_list)
{
    for (int i = 0; i < task_list->task_count; i++) {
        process_task_status(task_list, i);
        if (task_list->tasks[i].status != 0)
            i--;
    }
}

void print_jobs(background_task_list_t *task_list)
{
    char priority = ' ';
    const char *status_str = "Unknown";

    for (int i = 0; i < task_list->task_count; i++) {
        if (task_list->tasks[i].is_last == 1)
            priority = '+';
        if (task_list->tasks[i].is_last == 2)
            priority = '-';
        if (task_list->tasks[i].status == TASK_RUNNING)
            status_str = "Running";
        if (task_list->tasks[i].status == TASK_STOPPED)
            status_str = "Stopped";
        if (task_list->tasks[i].status == TASK_DONE)
            status_str = "Done";
        printf("[%d]  %c %s\t\t\t%s\n", i + 1,
            priority,
            status_str,
            task_list->tasks[i].command);
    }
}
