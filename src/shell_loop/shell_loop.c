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
#include <termios.h>

#include "shell_loop.h"
#include "execution_tree.h"
#include "history.h"

static struct termios old_termios;

static void disable_raw_mode(void)
{
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &old_termios);
}

static void enable_raw_mode(void)
{
    struct termios raw;

    tcgetattr(STDIN_FILENO, &old_termios);
    raw = old_termios;
    raw.c_lflag &= ~(ECHO | ICANON);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    atexit(disable_raw_mode);
}

static void print_prompt(void)
{
    if (isatty(0))
        write(1, "$> ", 3);
}

static void handle_sigint([[maybe_unused]] int signal)
{
    write(1, "\n", 1);
    print_prompt();
}

static char *get_input(void)
{
    char *input = malloc(MAX_INPUT_LENGTH);
    int length = 0;
    int cursor_pos = 0;

    if (!input)
        return NULL;
    memset(input, 0, MAX_INPUT_LENGTH);
    signal(SIGINT, handle_sigint);
    enable_raw_mode();
    print_prompt();
    process_input(input, &length, &cursor_pos);
    disable_raw_mode();
    return input;
}

static bool is_empty_command(const char *command)
{
    for (int i = 0; command[i] != '\0'; i++)
        if (command[i] != ' ' && command[i] != '\t' && command[i] != '\n')
            return false;
    return true;
}

static int obtain_exit_value(shell_context_t *shell_context)
{
    if (*shell_context->history->records == NULL)
        return 0;
    return (*shell_context->history->records)->exit_status;
}

static int handle_non_interactive_mode(shell_context_t *shell_context)
{
    char *input = NULL;
    size_t len = 0;

    while (getline(&input, &len, stdin) != -1) {
        if (strlen(input) == 0 || is_empty_command(input))
            continue;
        if (input[strlen(input) - 1] == '\n' && strlen(input) > 1)
            input[strlen(input) - 1] = '\0';
        add_history_record(shell_context->history, input,
            handle_execution(input, shell_context));
    }
    free(input);
    return obtain_exit_value(shell_context);
}

int shell_loop(shell_context_t *shell_context)
{
    char *input;

    if (!isatty(STDIN_FILENO))
        return handle_non_interactive_mode(shell_context);
    input = get_input();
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
    return obtain_exit_value(shell_context);
}
