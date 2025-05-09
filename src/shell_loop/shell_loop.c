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
#include "background.h"
#include "history.h"
#include "line_edition.h"

static struct termios old_termios;

void disable_raw_mode(void)
{
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &old_termios);
}

void enable_raw_mode(void)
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

static void handle_sigint([[maybe_unused]] int signal)
{
    write(1, "\n", 1);
    generate_command_prompt();
}

static char *get_input(history_t *history)
{
    char *input = malloc(MAX_INPUT_LENGTH);
    int length = 0;
    int cursor_pos = 0;

    if (!input)
        return NULL;
    memset(input, 0, MAX_INPUT_LENGTH);
    signal(SIGINT, handle_sigint);
    enable_raw_mode();
    generate_command_prompt();
    process_input(input, &length, &cursor_pos, history);
    disable_raw_mode();
    return input;
}

bool is_empty_command(const char *command)
{
    for (int i = 0; command[i] != '\0'; i++)
        if (command[i] != ' ' && command[i] != '\t' && command[i] != '\n')
            return false;
    return true;
}

int handle_non_interactive_mode(shell_context_t *shell_context)
{
    char *input = NULL;
    size_t len = 0;

    while (getline(&input, &len, stdin) != -1) {
        if (strlen(input) == 0 || is_empty_command(input))
            continue;
        if (input[strlen(input) - 1] == '\n' && strlen(input) > 1)
            input[strlen(input) - 1] = '\0';
        input = substitute_aliases(input, shell_context);
        shell_context->last_exit_status =
            handle_execution(input, shell_context);
    }
    free(input);
    return shell_context->last_exit_status;
}

static void clear_history_navigation_state(char *input)
{
    if (input != NULL)
        free(input);
    handle_history_navigation(NULL, NULL, NULL);
}

static int handle_interactive_mode(shell_context_t *shell_context)
{
    char *input = get_input(shell_context->history);

    while (input != NULL) {
        check_background_tasks(shell_context->background_tasks);
        if (strlen(input) == 0 || is_empty_command(input)) {
            free(input);
            input = get_input(shell_context->history);
            continue;
        }
        input = substitute_aliases(input, shell_context);
        shell_context->last_exit_status =
            handle_execution(input, shell_context);
        if (shell_context->has_exited)
            break;
        clear_history_navigation_state(input);
        input = get_input(shell_context->history);
    }
    free(input);
    return shell_context->last_exit_status;
}

int shell_loop(shell_context_t *shell_context)
{
    if (!isatty(STDIN_FILENO))
        return handle_non_interactive_mode(shell_context);
    return handle_interactive_mode(shell_context);
}
