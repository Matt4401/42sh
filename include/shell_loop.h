/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** shell loop header
*/

#ifndef SHELL_LOOP_H
    #define SHELL_LOOP_H

    #define MAX_INPUT_LENGTH 1024
    #define BLUE "\x1b[34m"
    #define GREEN "\x1b[32m"
    #define YELLOW "\x1b[33m"
    #define RESET "\x1b[0m"

    #include "shell_context.h"

void generate_command_prompt(void);
int shell_loop(shell_context_t *shell_context);
void process_input(char *input, int *length,
    int *cursor_pos, history_t *history);
char *substitute_aliases(char *input, shell_context_t *shell_context);
void disable_raw_mode(void);
void enable_raw_mode(void);
bool is_empty_command(const char *command);
int handle_non_interactive_mode(shell_context_t *shell_context);
void display_prompt(const char *username,
    const char *hostname, const char *cwd);
void format_cwd(char *cwd, const char *home_dir);

#endif //SHELL_LOOP_H
