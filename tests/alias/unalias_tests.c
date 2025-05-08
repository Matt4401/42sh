/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** unalias_tests
*/

/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** unalias_tests
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdlib.h>
#include <string.h>

#include "alias.h"
#include "builtin_commands.h"
#include "shell_context.h"

static void redirect_all_stdout(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(unalias, remove_existing_alias)
{
    alias_t *alias_list = NULL;

    add_alias(&alias_list, "name1", "value1");
    add_alias(&alias_list, "name2", "value2");

    remove_alias(&alias_list, "name1");

    cr_assert_not_null(alias_list);
    cr_assert_str_eq(alias_list->name, "name2");
    cr_assert_null(alias_list->next);

    remove_alias(&alias_list, "name2");
    cr_assert_null(alias_list);
}

Test(unalias, remove_nonexistent_alias)
{
    alias_t *alias_list = NULL;

    add_alias(&alias_list, "name1", "value1");
    add_alias(&alias_list, "name2", "value2");

    remove_alias(&alias_list, "nonexistent");

    cr_assert_not_null(alias_list);
    cr_assert_str_eq(alias_list->name, "name2");
    cr_assert_not_null(alias_list->next);
    cr_assert_str_eq(alias_list->next->name, "name1");

    while (alias_list) {
        alias_t *temp = alias_list;
        alias_list = alias_list->next;
        free(temp->name);
        free(temp->value);
        free(temp);
    }
}

Test(unalias, remove_alias_from_empty_list)
{
    alias_t *alias_list = NULL;

    remove_alias(&alias_list, "name1");

    cr_assert_null(alias_list);
}

Test(unalias, remove_multiple_aliases)
{
    alias_t *alias_list = NULL;

    add_alias(&alias_list, "name1", "value1");
    add_alias(&alias_list, "name2", "value2");
    add_alias(&alias_list, "name3", "value3");

    remove_alias(&alias_list, "name2");
    cr_assert_not_null(alias_list);
    cr_assert_str_eq(alias_list->name, "name3");
    cr_assert_not_null(alias_list->next);
    cr_assert_str_eq(alias_list->next->name, "name1");

    remove_alias(&alias_list, "name3");
    cr_assert_not_null(alias_list);
    cr_assert_str_eq(alias_list->name, "name1");
    cr_assert_null(alias_list->next);

    remove_alias(&alias_list, "name1");
    cr_assert_null(alias_list);
}

Test(unalias_builtin, remove_existing_alias)
{
    shell_context_t shell_context = {0};
    shell_context.alias_list = NULL;

    char *add_command1[] = {"alias", "name1", "value1"};
    char *add_command2[] = {"alias", "name2", "value2"};
    alias_builtin(add_command1, 3, &shell_context);
    alias_builtin(add_command2, 3, &shell_context);

    char *unalias_command[] = {"unalias", "name1"};
    unalias_builtin(unalias_command, 2, &shell_context);

    cr_assert_not_null(shell_context.alias_list);
    cr_assert_str_eq(shell_context.alias_list->name, "name2");
    cr_assert_null(shell_context.alias_list->next);

    while (shell_context.alias_list) {
        alias_t *temp = shell_context.alias_list;
        shell_context.alias_list = shell_context.alias_list->next;
        free(temp->name);
        free(temp->value);
        free(temp);
    }
}

Test(unalias_builtin, remove_nonexistent_alias)
{
    shell_context_t shell_context = {0};
    shell_context.alias_list = NULL;

    char *add_command1[] = {"alias", "name1", "value1"};
    char *add_command2[] = {"alias", "name2", "value2"};
    alias_builtin(add_command1, 3, &shell_context);
    alias_builtin(add_command2, 3, &shell_context);

    char *unalias_command[] = {"unalias", "nonexistent"};
    unalias_builtin(unalias_command, 2, &shell_context);

    cr_assert_not_null(shell_context.alias_list);
    cr_assert_str_eq(shell_context.alias_list->name, "name2");
    cr_assert_not_null(shell_context.alias_list->next);
    cr_assert_str_eq(shell_context.alias_list->next->name, "name1");

    while (shell_context.alias_list) {
        alias_t *temp = shell_context.alias_list;
        shell_context.alias_list = shell_context.alias_list->next;
        free(temp->name);
        free(temp->value);
        free(temp);
    }
}

Test(unalias_builtin, remove_multiple_aliases)
{
    shell_context_t shell_context = {0};
    shell_context.alias_list = NULL;

    char *add_command1[] = {"alias", "name1", "value1"};
    char *add_command2[] = {"alias", "name2", "value2"};
    char *add_command3[] = {"alias", "name3", "value3"};
    alias_builtin(add_command1, 3, &shell_context);
    alias_builtin(add_command2, 3, &shell_context);
    alias_builtin(add_command3, 3, &shell_context);

    char *unalias_command[] = {"unalias", "name2", "name3"};
    unalias_builtin(unalias_command, 3, &shell_context);

    cr_assert_not_null(shell_context.alias_list);
    cr_assert_str_eq(shell_context.alias_list->name, "name1");
    cr_assert_null(shell_context.alias_list->next);

    while (shell_context.alias_list) {
        alias_t *temp = shell_context.alias_list;
        shell_context.alias_list = shell_context.alias_list->next;
        free(temp->name);
        free(temp->value);
        free(temp);
    }
}

Test(unalias_builtin, invalid_usage, .init = redirect_all_stdout)
{
    shell_context_t shell_context = {0};
    shell_context.alias_list = NULL;

    char *unalias_command[] = {"unalias"};
    int result = unalias_builtin(unalias_command, 1, &shell_context);

    cr_assert_eq(result, 1);
    cr_assert_stderr_eq_str("unalias: usage: unalias name [name ...]\n");
}