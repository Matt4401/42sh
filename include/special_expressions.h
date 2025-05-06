/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** special expressions header
*/

#ifndef SPECIAL_EXPRESSIONS_H
    #define SPECIAL_EXPRESSIONS_H

    #define NB_SPECIAL_EXPRESSIONS 3

    #define HOME_ENV_ERR "No $home variable set.\n"
    #define LAST_EXIT_ERR "Cannot access to last exit.\n"
    #define LAST_CMD_ERR "0: Event not found.\n"

    #define HOME_OG_EXPRESSION_LEN 1
    #define LAST_EXIT_OG_EXPRESSION_LEN 2
    #define LAST_CMD_OG_EXPRESSION_LEN 2

    #define MAX_INT_LEN 12

    #define BS_NEWLINE        '\n'
    #define BS_TAB            '\t'
    #define BS_CARRIAGERETURN '\r'
    #define BS_BACKSPACE      '\b'
    #define BS_BELL           '\a'
    #define BS_FORMFEED       '\f'
    #define BS_VERTICALTAB    '\v'
    #define BS_BACKSLASH      '\\'
    #define BS_DOUBLEQUOTE    '"'
    #define BS_SINGLEQUOTE    '\''
    #define BS_NULL           '\0'


    #include "history.h"
    #include "shell_context.h"

typedef struct {
    char *original_expr;
    int original_expr_len;
    char *(*substitution_getter) (const shell_context_t *shell_context);
    char *error_message;
} special_expr_t;

typedef struct {
    char pattern;
    char replacement;
} backslashs_t;

typedef struct {
    char *input;
    char *result;
    size_t len;
    size_t i;
    size_t j;
} backslash_ctx_t;

special_expr_t *find_special_expr(const char *expression,
    special_expr_t **special_expressions);
void free_special_expr(special_expr_t **special_expressions);
special_expr_t **get_special_expr(const environment_t *envp,
    const history_t *history);
int get_translated_string_size(char *command,
    special_expr_t **special_expressions);
char *handle_special_expr(char *command, special_expr_t **special_expressions);
char *manage_backslashs(const char *input);
char get_backslashs_replacement(char c);
void process_backslash_sequence(backslash_ctx_t *ctx);
backslash_ctx_t init_ctx_struct(char *input, int len, char *result);


history_record_t *get_last_history_record(const history_t *history);

// Substitution getter

char *get_home_directory(const shell_context_t *shell_context);
char *get_last_exit_status(const shell_context_t *shell_context);
char *get_last_command(const shell_context_t *shell_context);

extern const special_expr_t special_expressions[];

#endif //SPECIAL_EXPRESSIONS_H
