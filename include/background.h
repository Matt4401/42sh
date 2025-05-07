/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** background
*/

#ifndef BACKGROUND_TASKS_H
    #define BACKGROUND_TASKS_H

    #define MAX_TASKS 128

    #include <sys/types.h>

typedef struct background_task {
    pid_t pid;
    char *command;
    int status;
} background_task_t;

void add_background_task(pid_t pid, const char *command);
void check_background_tasks(void);
void print_jobs(void);

#endif // BACKGROUND_TASKS_H