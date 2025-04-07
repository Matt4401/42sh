/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** test execution tree
*/

#include <criterion/criterion.h>

#include "execution_tree.h"
#include "my.h"


static char *envp[1];
static shell_context_t *shell_context;

static void init_get_formatted_command(void)
{
    envp[0] = my_strdup("HOME=homedir");
    shell_context = create_shell_context(envp);
}

TestSuite(exec_tree, .init=init_get_formatted_command);

Test(exec_tree, build_execution_tree_null_command) {
    const char *command = NULL;
    const exec_tree_t *tree = build_execution_tree(command, shell_context);

    cr_assert_null(tree);
}

Test(exec_tree, build_execution_tree_empty_command) {
    const char *command = "";
    const exec_tree_t *tree = build_execution_tree(command, shell_context);

    cr_assert_null(tree);
}

Test(exec_tree, build_execution_tree_single_command) {
    const char *command = my_strdup("ls");
    const exec_tree_t *tree = build_execution_tree(command, shell_context);

    cr_assert_not_null(tree);
    cr_assert_str_eq(tree->command[0], "ls");
    cr_assert_null(tree->operator);
    cr_assert_null(tree->left_child);
    cr_assert_null(tree->right_child);
}

Test(exec_tree, build_execution_tree_with_operator) {
    const char *command = my_strdup("ls | grep tty");
    const exec_tree_t *tree = build_execution_tree(command, shell_context);

    cr_assert_not_null(tree);
    cr_assert_not_null(tree->operator);
    cr_assert_str_eq(tree->operator->operator, "|");
    cr_assert_not_null(tree->left_child);
    cr_assert_not_null(tree->right_child);
    cr_assert_str_eq(tree->left_child->command[0], "ls");
    cr_assert_str_eq(tree->right_child->command[0], "grep");
    cr_assert_str_eq(tree->right_child->command[1], "tty");
}

Test(exec_tree, build_execution_tree_with_multiple_operators) {
    const char *command = my_strdup("ls -l /dev| grep tty ;echo done");
    const exec_tree_t *tree = build_execution_tree(command, shell_context);
    cr_assert_not_null(tree);
    cr_assert_not_null(tree->operator);
    cr_assert_str_eq(tree->operator->operator, ";");
    cr_assert_not_null(tree->left_child);
    cr_assert_not_null(tree->right_child);

    cr_assert_str_eq(tree->right_child->command[0], "echo");
    cr_assert_str_eq(tree->right_child->command[1], "done");

    cr_assert_not_null(tree->left_child->operator);
    cr_assert_str_eq(tree->left_child->operator->operator, "|");

    cr_assert_not_null(tree->left_child->left_child);
    cr_assert_str_eq(tree->left_child->left_child->command[0], "ls");
    cr_assert_str_eq(tree->left_child->left_child->command[1], "-l");
    cr_assert_str_eq(tree->left_child->left_child->command[2], "/dev");

    cr_assert_not_null(tree->left_child->right_child);
    cr_assert_str_eq(tree->left_child->right_child->command[0], "grep");
    cr_assert_str_eq(tree->left_child->right_child->command[1], "tty");
}
