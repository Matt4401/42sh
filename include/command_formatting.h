/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** my env header
*/


#ifndef COMMAND_FORMATTING_H
    #define COMMAND_FORMATTING_H

    #include "operators.h"
    #include "shell_context.h"
    #include "special_expressions.h"

typedef enum {
    SINGLE_QUOTE,
    DOUBLE_QUOTE,
    NONE
} delimiter_type_t;

typedef struct {
    delimiter_type_t type;
    char *opening;
    char *closing;
} delimiter_t;

typedef struct {
    char *token;
    delimiter_type_t surrounded_by;
} command_token_t;

extern const delimiter_t delimiters[];

int count_command_tokens(const char *command);
char **get_formatted_command(const char *command,
    const shell_context_t *shell_context);
const operator_t *find_operator_reference(const char *str);
const special_expr_t *find_special_expression_reference(const char *token);
bool substitute_special_expression(char **og_token,
    const special_expr_t *special_expression,
    const shell_context_t *shell_context);
bool translate_command(char **command, const shell_context_t *shell_context);

#endif //COMMAND_FORMATTING_H
