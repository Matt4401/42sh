/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** operators header
*/


#ifndef OPERATORS_H
    #define OPERATORS_H

    #define NB_OPERATORS 8

    #define SEMICOLON_LEN 1
    #define OR_LEN 2
    #define AND_LEN 2
    #define PIPE_LEN 1
    #define DOUBLE_REDIRECTION_LEN 2
    #define SINGLE_REDIRECTION_LEN 1

    #define SEMICOLON_PRIORITY 0.0
    #define PIPE_PRIORITY 1.0
    #define REDIRECTION_PRIORITY 2.0

    #define HIGHEST_PRIORITY 0.0
    #define LOWEST_PRIORITY 10.0

    #include "shell_context.h"

struct exec_tree_s;

typedef struct {
    char *operator;
    float priority_level;
    int len;
    int (*associated_function) (const struct exec_tree_s *left_child,
        const struct exec_tree_s *right_child,
        const shell_context_t *shell_context);
} operator_t;

extern const operator_t operators[];

#endif //OPERATORS_H
