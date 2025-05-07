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

static background_task_t tasks[MAX_TASKS];
static int task_count = 0;

void add_background_task(pid_t pid, const char *command) {
    if (task_count >= MAX_TASKS) {
        fprintf(stderr, "Too many background tasks\n");
        return;
    }
    tasks[task_count].pid = pid;
    tasks[task_count].command = strdup(command);
    if (!tasks[task_count].command) {
        perror("strdup");
        return;
    }
    tasks[task_count].status = 0;
    printf("[%d] %d\n", task_count + 1, pid);
    task_count++;
}

void check_background_tasks(void)
{
    for (int i = 0; i < task_count; i++) {
        if (tasks[i].status == 0) {
            int status;
            pid_t result = waitpid(tasks[i].pid, &status, WNOHANG);
            if (result > 0) {
                printf("[%d]\tDone\t\t%s\n", i + 1, tasks[i].command);
                free(tasks[i].command);
                for (int j = i; j < task_count - 1; j++) {
                    tasks[j] = tasks[j + 1];
                }
                task_count--;
                i--;
            } else if (result == -1) {
                perror("waitpid");
            }
        }
    }
}

void print_jobs(void) {
    for (int i = 0; i < task_count; i++) {
        printf("[%d]  + %s\t\t\t     %s\n", i + 1,
               tasks[i].status == 0 ? "Running" : "Done",
               tasks[i].command);
    }
}