/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** tests get_tokenized_command
*/

#include <stdlib.h>
#include <criterion/criterion.h>

#include "command_tokenizing.h"

static char *envp[1];
static shell_context_t *shell_context;

static void init_get_tokenized_command(void)
{
    envp[0] = strdup("HOME=homedir");
    shell_context = create_shell_context(envp);
}

TestSuite(get_tokenized_command, .init=init_get_tokenized_command);

Test(get_tokenized_command, empty_command)
{
    char *command = strdup("");
    char **result = get_tokenized_command(command, shell_context);
    free(command);

    cr_assert_null(result);
}

Test(get_tokenized_command, valid_case1) {
    char *command = strdup("ls -l");
    char **result = get_tokenized_command(command, shell_context);
    free(command);

    cr_assert_not_null(result);
    cr_assert_str_eq(result[0], "ls");
    cr_assert_str_eq(result[1], "-l");
    cr_assert_null(result[2]);
    free(result);
}

Test(get_tokenized_command, valid_case2) {
    char *command = strdup("ls -l | grep tty");
    char **result = get_tokenized_command(command, shell_context);
    free(command);

    cr_assert_not_null(result);
    cr_assert_str_eq(result[0], "ls");
    cr_assert_str_eq(result[1], "-l");
    cr_assert_str_eq(result[2], "|");
    cr_assert_str_eq(result[3], "grep");
    cr_assert_str_eq(result[4], "tty");
    cr_assert_null(result[5]);
    free(result);
}

Test(get_tokenized_command, valid_case3) {
    char *command = strdup("ls -l|grep tty");
    char **result = get_tokenized_command(command, shell_context);
    free(command);

    cr_assert_not_null(result);
    cr_assert_str_eq(result[0], "ls");
    cr_assert_str_eq(result[1], "-l");
    cr_assert_str_eq(result[2], "|");
    cr_assert_str_eq(result[3], "grep");
    cr_assert_str_eq(result[4], "tty");
    cr_assert_null(result[5]);
    free(result);
}

Test(get_tokenized_command, valid_case4) {
    char *command = strdup("ls -l |grep tty| wc -l");
    char **result = get_tokenized_command(command, shell_context);
    free(command);

    cr_assert_not_null(result);
    cr_assert_str_eq(result[0], "ls");
    cr_assert_str_eq(result[1], "-l");
    cr_assert_str_eq(result[2], "|");
    cr_assert_str_eq(result[3], "grep");
    cr_assert_str_eq(result[4], "tty");
    cr_assert_str_eq(result[5], "|");
    cr_assert_str_eq(result[6], "wc");
    cr_assert_str_eq(result[7], "-l");
    cr_assert_null(result[8]);
    free(result);
}

Test(get_tokenized_command, special_expression_tilde) {
    char *command = strdup("cd ~");
    char **result = get_tokenized_command(command, shell_context);
    free(command);

    cr_assert_not_null(result);
    cr_assert_str_eq(result[0], "cd");
    cr_assert_str_eq(result[1], "homedir");
    cr_assert_null(result[2]);
    free(result);
}

Test(get_tokenized_command, special_expression_dollar_question) {
    char *command = strdup("echo $?");
    add_history_record(shell_context->history, "previous_command", 1);
    char **result = get_tokenized_command(command, shell_context);
    free(command);

    cr_assert_not_null(result);
    cr_assert_str_eq(result[0], "echo");
    cr_assert_str_eq(result[1], "1");
    cr_assert_null(result[2]);
    free(result);
}

Test(get_tokenized_command, special_expression_double_exclamation) {
    char *command = strdup("echo !!");
    add_history_record(shell_context->history, "Hello", 1);
    char **result = get_tokenized_command(command, shell_context);
    free(command);

    cr_assert_not_null(result);
    cr_assert_str_eq(result[0], "echo");
    cr_assert_str_eq(result[1], "Hello");
    cr_assert_null(result[2]);
    free(result);
}
