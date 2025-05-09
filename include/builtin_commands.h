/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** built-in commands header
*/

#ifndef BUILTIN_COMMANDS_H
    #define BUILTIN_COMMANDS_H

    #include "shell_context.h"

    #define NB_BUILTIN_COMMANDS 15
    #define MAX_PATH_LENGTH 4096

    #define EXIT_EXPRESSION_SYNTAX_MESSAGE "exit: Expression Syntax."
    #define EXIT_BADLY_FORMED_NUMBER_MESSAGE "exit: Badly formed number."

int my_cd(char **command, int nb_args,
    shell_context_t *shell_context);
int display_env(char **command, int nb_args,
    shell_context_t *shell_context);
int set_env_var(char **command, int nb_args,
    shell_context_t *shell_context);
int unset_env_var(char **command, int nb_args,
    shell_context_t *shell_context);
int set_function(char **command, int nb_args,
    shell_context_t *shell_context);
int unset_function(char **command, int nb_args,
    shell_context_t *shell_context);
int alias_builtin(char **command, int nb_args,
    shell_context_t *shell_context);
int print_history(char **command, int nb_args,
    shell_context_t *shell_context);
int unalias_builtin(char **command, int nb_args,
    shell_context_t *shell_context);
int where_builtin(char **command, int nb_args,
    shell_context_t *shell_context);
int which_builtin(char **command, int nb_args,
    shell_context_t *shell_context);
int jobs_builtin(char **command, int nb_args,
    shell_context_t *shell_context);
int fg_builtin(char **command, int nb_args,
    shell_context_t *shell_context);
int kill_builtin(char **command, int nb_args,
    shell_context_t *shell_context);
int exit_builtin(char **command, int nb_args,
    shell_context_t *shell_context);

typedef struct {
    char *command;
    int (*associated_function)(char **command, int nb_args,
        shell_context_t *shell_context);
} builtin_command_t;

extern const builtin_command_t builtin_commands[];

const builtin_command_t *get_builtin_reference(const char *command);
int generic_where_which(char **command, int nb_args,
    shell_context_t *shell_context, int stop_after_first);
int check_executable(const char *command, int stop_after_first);
int process_command(char *command, shell_context_t *shell_context,
    int stop_after_first, int *return_status);

#endif //BUILTIN_COMMANDS_H
