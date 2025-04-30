/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** test execution tree
*/

#include <criterion/criterion.h>

#include "command_tokenizing.h"
#include "execution_tree.h"

static char *envp[1];
static shell_context_t *shell_context;

static void init_get_tokenized_command(void)
{
    envp[0] = strdup("HOME=homedir");
    shell_context = create_shell_context(envp);
}

TestSuite(exec_tree, .init=init_get_tokenized_command);

Test(exec_tree, build_execution_tree_null_command) {
    command_token_t **command = NULL;
    const exec_tree_t *tree = build_execution_tree(command, shell_context);

    cr_assert_null(tree);
}

Test(exec_tree, build_execution_tree_empty_command, .init=init_get_tokenized_command) {
    command_token_t **command = get_tokenized_command("", shell_context);
    const exec_tree_t *tree = build_execution_tree(command, shell_context);

    cr_assert_null(tree);
}

Test(exec_tree, build_execution_tree_single_command) {
    command_token_t **command = get_tokenized_command("ls", shell_context);
    const exec_tree_t *tree = build_execution_tree(command, shell_context);

    cr_assert_not_null(tree);
    cr_assert_str_eq(tree->command[0]->token, "ls");
    cr_assert_null(tree->operator);
    cr_assert_null(tree->left_child);
    cr_assert_null(tree->right_child);
}

Test(exec_tree, build_execution_tree_with_operator) {
    command_token_t **command = get_tokenized_command("ls /dev | grep tty", shell_context);
    const exec_tree_t *tree = build_execution_tree(command, shell_context);

    cr_assert_not_null(tree);
    cr_assert_not_null(tree->operator);
    cr_assert_str_eq(tree->operator->operator, "|");
    cr_assert_not_null(tree->left_child);
    cr_assert_not_null(tree->right_child);
    cr_assert_str_eq(tree->left_child->command[0]->token, "ls");
    cr_assert_str_eq(tree->left_child->command[1]->token, "/dev");
    cr_assert_str_eq(tree->right_child->command[0]->token, "grep");
    cr_assert_str_eq(tree->right_child->command[1]->token, "tty");
}

Test(exec_tree, build_execution_tree_with_multiple_operators) {
    command_token_t **command = get_tokenized_command("ls -l /dev | grep tty;echo done", shell_context);
    const exec_tree_t *tree = build_execution_tree(command, shell_context);
    cr_assert_not_null(tree);
    cr_assert_not_null(tree->operator);
    cr_assert_str_eq(tree->operator->operator, ";");
    cr_assert_not_null(tree->left_child);
    cr_assert_not_null(tree->right_child);

    cr_assert_str_eq(tree->right_child->command[0]->token, "echo");
    cr_assert_str_eq(tree->right_child->command[1]->token, "done");

    cr_assert_not_null(tree->left_child->operator);
    cr_assert_str_eq(tree->left_child->operator->operator, "|");

    cr_assert_not_null(tree->left_child->left_child);
    cr_assert_str_eq(tree->left_child->left_child->command[0]->token, "ls");
    cr_assert_str_eq(tree->left_child->left_child->command[1]->token, "-l");
    cr_assert_str_eq(tree->left_child->left_child->command[2]->token, "/dev");

    cr_assert_not_null(tree->left_child->right_child);
    cr_assert_str_eq(tree->left_child->right_child->command[0]->token, "grep");
    cr_assert_str_eq(tree->left_child->right_child->command[1]->token, "tty");
}
