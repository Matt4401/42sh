/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** shell loop header
*/

#ifndef SHELL_LOOP_H
    #define SHELL_LOOP_H

    #define MAX_INPUT_LENGTH 1024

    #include "shell_context.h"

int shell_loop(shell_context_t *shell_context);
void process_input(char *input, int *length, int *cursor_pos);

#endif //SHELL_LOOP_H
