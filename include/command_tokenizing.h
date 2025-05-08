/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** my env header
*/


#ifndef COMMAND_TOKENIZING_H
    #define COMMAND_TOKENIZING_H

    #include "operators.h"
    #include "shell_context.h"
    #include "special_expressions.h"

    #define OPENING_PARENTHESIS '('
    #define CLOSING_PARENTHESIS ')'
    #define OPENING_BRACES '{'
    #define CLOSING_BRACES '}'
    #define BACKTICKS_CHAR '`'
    #define DOLLAR_SIGN '$'

typedef enum {
    SINGLE_QUOTE,
    DOUBLE_QUOTE,
    NONE
} inhibitor_type_t;

typedef struct {
    inhibitor_type_t inhibitor_type;
    int opening_idx;
    int closing_idx;
} inhibitor_interval_t;

typedef struct {
    char *token;
    inhibitor_interval_t *inhibitor_intervals;
    int nb_intervals;
} command_token_t;

typedef struct command_token_node {
    command_token_t *command_token;
    struct command_token_node *next;
} command_token_node_t;


typedef struct {
    inhibitor_type_t type;
    char *opening_str;
    char *closing_str;
    int len;
} inhibitor_t;

typedef struct {
    const char *command;
    int idx;
    int token_len;
    command_token_t *token;
} tokenized_parenthesis_t;

typedef struct invalid_parenthesis_s {
    const char *previous_token;
    command_token_t *token;
    const char *command;
    int last_token_end;
    int current_idx;
    command_token_node_t **tokenized_command;
    int *idx;
} invalid_parenthesis_t;


    #define NB_INHIBITORS 2

    #define SINGLE_QUOTE_LEN 1
    #define DOUBLE_QUOTE_LEN 1

extern const inhibitor_t inhibitors[];

int get_command_len(command_token_node_t **command);
const operator_t *find_operator_reference(const char *str);
const special_expr_t *find_special_expression_reference(const char *token);
bool substitute_special_expression(char **og_token,
    const special_expr_t *special_expression,
    const shell_context_t *shell_context);
bool translate_command(command_token_t **command,
    const shell_context_t *shell_context);
char **command_into_string_array(command_token_node_t **command);
command_token_t *get_next_token(const char *command, int *idx,
    environment_t *env);
bool is_space(const char c);
command_token_t *expand_token_with_vars(environment_t *env,
    command_token_t *next_token, int *idx);

const inhibitor_t *find_opening_inhibitor_reference(const char *str);
void add_token_node(command_token_node_t **tokenized,
    command_token_t *new_token);
void free_command_token(command_token_t *command_token);
void free_tokenized_command(command_token_node_t **command);
command_token_node_t **get_tokenized_command(const char *command,
    const shell_context_t *shell_context);
bool add_inhibitor_interval(command_token_t *command_token,
    inhibitor_type_t inhibitor_type, int opening_idx, int closing_idx);
command_token_t *get_command_n_token(command_token_node_t **command, int n);
int handle_parentheses(command_token_t *next_token,
    const char *command, int *idx, int *token_len);
bool concatenate_with_final_token(char **final_token,
    const char *command, const int len);
int handle_backticks(command_token_t *next_token,
    const char *command, int *idx, int *token_len);
int handle_inhibitors(command_token_t *next_token, const char *command,
    int *idx, int *token_len);
int handle_operators(command_token_t *command_token,
    const char *command, int *idx, const bool accept_operator);

#endif //COMMAND_TOKENIZING_H
