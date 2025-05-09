/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** execution tree header
*/


#ifndef EXECUTION_TREE_H
    #define EXECUTION_TREE_H

    #define PATH_ENV_VAR "PATH"
    #define LOCAL_PATH_VAR "path"
    #define MAX_CMD_RESULT 4096

    #include <sys/types.h>

    #include "command_tokenizing.h"
    #include "operators.h"
    #include "shell_context.h"

typedef struct exec_tree_s {
    command_token_node_t **command;
    const operator_t *operator;
    struct exec_tree_s *left_child;
    struct exec_tree_s *right_child;
} exec_tree_t;

typedef struct {
    command_token_node_t **left;
    command_token_node_t **right;
} string_array_split_t;

typedef enum {
    BUILTIN,
    EXTERNAL
} command_type_t;

typedef struct {
    command_type_t command_type;
    char *binary_path;
} command_info_t;

typedef struct backtick_sct_s {
    char *before;
    char *inner;
    char *after;
    char *output;
    int pipefd[2];
    int saved_stdout;
} backtick_sections_t;

bool fill_execution_tree(exec_tree_t *tree, command_token_node_t **command);
exec_tree_t *build_execution_tree(command_token_node_t **tokenized_command,
    const shell_context_t *shell_context);
int execute_tree(const exec_tree_t *tree,
    const shell_context_t *shell_context);
void free_execution_tree(exec_tree_t *tree);
int get_highest_priority_operator_index(command_token_node_t **command);
string_array_split_t *split_command(command_token_node_t **command,
    int split_idx);

// BACKSLASHS PART
bool command_in_quotes(command_token_t *token);
char **replace_expanded(int i, char **expanded);
char **unescape_command_arguments(char **expanded,
    command_token_node_t *head);

// SET
int handle_multiple_set(char **command, int nb_args,
    shell_context_t *shell_context, int i);

//EXECUTION
char *get_binary(const char *command, const environment_t *envp);
int handle_execution(const char *command,
    const shell_context_t *shell_context);
bool is_path(const char *command);
int get_nb_args(char **command);
command_info_t *get_command_info(const char *command_name,
    const environment_t *env);
int execute_command(const command_info_t *command_info, char **command,
    char **env_array, const shell_context_t *shell_context);
void print_execve_error(const char *executable_path);
void handle_child_signal(int status);
int get_exit_status(int status);
char *replace_backticks_with_output(const char *arg,
    const shell_context_t *shell_context);

// SPECIALS EXECUTIONS
int handle_parenthesis_execution(char **formatted_command, int i,
    const shell_context_t *shell_context);
int handle_backticks_execution(char **formatted_command,
    int i, const shell_context_t *shell_context);

pid_t execute_input_redirected_command(const exec_tree_t *command,
    const shell_context_t *shell_context, int input_fd);
int handle_and(const exec_tree_t *left_child, const exec_tree_t *right_child,
    const shell_context_t *shell_context);
int handle_default_execution(const exec_tree_t *tree,
    const shell_context_t *shell_context);
int handle_semicolon(const exec_tree_t *left_child,
    const exec_tree_t *right_child, const shell_context_t *shell_context);
int handle_double_right_redirection(const exec_tree_t *left_child,
    const exec_tree_t *right_child, const shell_context_t *shell_context);
int handle_or(const exec_tree_t *left_child, const exec_tree_t *right_child,
    const shell_context_t *shell_context);
int handle_pipe(const exec_tree_t *left_child,
    const exec_tree_t *right_child, const shell_context_t *shell_context);
int handle_single_right_redirection(const exec_tree_t *left_child,
    const exec_tree_t *right_child, const shell_context_t *shell_context);
int handle_single_left_redirection(const exec_tree_t *left_child,
    const exec_tree_t *right_child, const shell_context_t *shell_context);
int handle_double_left_redirection(const exec_tree_t *left_child,
    const exec_tree_t *right_child, const shell_context_t *shell_context);
int handle_background(const exec_tree_t *left_child,
    const exec_tree_t *right_child, const shell_context_t *shell_context);
#endif //EXECUTION_TREE_H
