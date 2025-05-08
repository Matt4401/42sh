/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** operators header
*/


#ifndef OPERATORS_H
    #define OPERATORS_H

    #define NB_OPERATORS 9

    #define SEMICOLON_LEN 1
    #define OR_LEN 2
    #define AND_LEN 2
    #define PIPE_LEN 1
    #define DOUBLE_REDIRECTION_LEN 2
    #define SINGLE_REDIRECTION_LEN 1
    #define BACKGROUND_LEN 1

    #define BACKGROUND_PRIORITY 0.0
    #define SEMICOLON_PRIORITY 1.0
    #define OR_PRIORITY 2.0
    #define AND_PRIORITY 3.0
    #define PIPE_PRIORITY 4.0
    #define REDIRECTION_PRIORITY 5.0

    #define HIGHEST_PRIORITY 0.0
    #define LOWEST_PRIORITY 10.0

    #define NULL_COMMAND_ERROR_MESSAGE "Invalid null command.\n"
    #define NO_REDIRECT_ERROR_MESSAGE "Missing name for redirect.\n"
    #define AMBIGUOUS_OUTPUT_MESSAGE "Ambiguous output redirect.\n"

    #include "shell_context.h"

struct exec_tree_s;

typedef enum {
    SEMICOLON,
    AND,
    OR,
    PIPE,
    DOUBLE_RIGHT_REDIRECTION,
    SINGLE_RIGHT_REDIRECTION,
    DOUBLE_LEFT_REDIRECTION,
    SINGLE_LEFT_REDIRECTION,
    BACKGROUND,
} operator_id_t;

typedef struct {
    char *operator;
    operator_id_t id;
    float priority_level;
    int len;
    int (*associated_function) (const struct exec_tree_s *left_child,
        const struct exec_tree_s *right_child,
        const shell_context_t *shell_context);
    bool (*null_operand_checker) (bool is_left_null, bool is_right_null);
} operator_t;

extern const operator_t operators[];

bool and_operator_null_operand_checker(bool is_left_null, bool is_right_null);
bool tolerant_null_operand_checker(bool is_left_null, bool is_right_null);
bool redirection_null_operand_checker(bool is_left_null, bool is_right_null);
bool intolerant_null_operand_checker(bool is_left_null, bool is_right_null);

#endif //OPERATORS_H
