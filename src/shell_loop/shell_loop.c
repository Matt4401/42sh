/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** shell loop
*/

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "shell_loop.h"
#include "execution_tree.h"
#include "history.h"

static void print_prompt(void)
{
    if (isatty(0))
        printf("$> ");
}

static void handle_sigint([[maybe_unused]] int signal)
{
    printf("\n");
    print_prompt();
}

static char *get_input(void)
{
    char *input = NULL;
    size_t input_size = 0;
    int input_len;

    signal(SIGINT, handle_sigint);
    print_prompt();
    if (getline(&input, &input_size, stdin) == -1)
        return NULL;
    input_len = strlen(input);
    if (input[input_len - 1] == '\n')
        input[input_len - 1] = '\0';
    return input;
}

static bool is_empty_command(const char *command)
{
    for (int i = 0; command[i] != '\0'; i++)
        if (command[i] != ' ' && command[i] != '\t')
            return false;
    return true;
}

int shell_loop(shell_context_t *shell_context)
{
    char *input = get_input();

    while (input != NULL && strcmp(input, "exit") != 0) {
        if (strlen(input) == 0 || is_empty_command(input)) {
            free(input);
            input = get_input();
            continue;
        }
        add_history_record(shell_context->history, input,
            handle_execution(input, shell_context));
        free(input);
        input = get_input();
    }
    free(input);
    if (*shell_context->history->records == NULL)
        return 0;
    return (*shell_context->history->records)->exit_status;
}
