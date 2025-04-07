/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** tests get_formatted_command
*/

#include <criterion/criterion.h>
#include <stdlib.h>

#include "command_formatting.h"
#include "my.h"

static char *envp[1];
static shell_context_t *shell_context;

static void init_get_formatted_command(void)
{
    envp[0] = my_strdup("HOME=homedir");
    shell_context = create_shell_context(envp);
}

TestSuite(get_formatted_command, .init=init_get_formatted_command);

Test(get_formatted_command, empty_command)
{
    char *command = my_strdup("");
    char **result = get_formatted_command(command, shell_context);
    free(command);

    cr_assert_null(result);
}

Test(get_formatted_command, valid_case1) {
    char *command = my_strdup("ls -l");
    char **result = get_formatted_command(command, shell_context);
    free(command);

    cr_assert_not_null(result);
    cr_assert_str_eq(result[0], "ls");
    cr_assert_str_eq(result[1], "-l");
    cr_assert_null(result[2]);
    free(result);
}

Test(get_formatted_command, valid_case2) {
    char *command = my_strdup("ls -l | grep tty");
    char **result = get_formatted_command(command, shell_context);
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

Test(get_formatted_command, valid_case3) {
    char *command = my_strdup("ls -l|grep tty");
    char **result = get_formatted_command(command, shell_context);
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

Test(get_formatted_command, valid_case4) {
    char *command = my_strdup("ls -l |grep tty| wc -l");
    char **result = get_formatted_command(command, shell_context);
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

Test(get_formatted_command, special_expression_tilde) {
    char *command = my_strdup("cd ~");
    char **result = get_formatted_command(command, shell_context);
    free(command);

    cr_assert_not_null(result);
    cr_assert_str_eq(result[0], "cd");
    cr_assert_str_eq(result[1], "homedir");
    cr_assert_null(result[2]);
    free(result);
}

Test(get_formatted_command, special_expression_dollar_question) {
    char *command = my_strdup("echo $?");
    add_history_record(shell_context->history, "previous_command", 1);
    char **result = get_formatted_command(command, shell_context);
    free(command);

    cr_assert_not_null(result);
    cr_assert_str_eq(result[0], "echo");
    cr_assert_str_eq(result[1], "1");
    cr_assert_null(result[2]);
    free(result);
}

Test(get_formatted_command, special_expression_double_exclamation) {
    char *command = my_strdup("echo !!");
    add_history_record(shell_context->history, "Hello", 1);
    char **result = get_formatted_command(command, shell_context);
    free(command);

    cr_assert_not_null(result);
    cr_assert_str_eq(result[0], "echo");
    cr_assert_str_eq(result[1], "Hello");
    cr_assert_null(result[2]);
    free(result);
}
