/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** background
*/

#ifndef BACKGROUND_TASKS_H
    #define BACKGROUND_TASKS_H

    #define MAX_TASKS 128
    #define TASK_RUNNING 0
    #define TASK_STOPPED 1
    #define TASK_DONE 2

    #include <sys/types.h>

typedef struct background_task {
    pid_t pid;
    char *command;
    int status;
    int is_last;
} background_task_t;

typedef struct background_task_list {
    background_task_t tasks[MAX_TASKS];
    int task_count;
} background_task_list_t;

void add_background_task(background_task_list_t *task_list,
    pid_t pid, const char *command);
void check_background_tasks(background_task_list_t *task_list);
void print_jobs(background_task_list_t *task_list);
void handle_completed_task(background_task_list_t *task_list, int index);

#endif // BACKGROUND_TASKS_H
