/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** alias_tests
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdlib.h>
#include <string.h>

#include "shell_context.h"
#include "builtin_commands.h"
#include "alias.h"

static void redirect_all_stdout(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(alias, create_alias)
{
    alias_t *alias = create_alias("name", "value");

    cr_assert_not_null(alias);
    cr_assert_str_eq(alias->name, "name");
    cr_assert_str_eq(alias->value, "value");
    cr_assert_null(alias->next);

    free(alias->name);
    free(alias->value);
    free(alias);
}

Test(alias, add_alias)
{
    alias_t *alias_list = NULL;

    add_alias(&alias_list, "name1", "value1");
    cr_assert_not_null(alias_list);
    cr_assert_str_eq(alias_list->name, "name1");
    cr_assert_str_eq(alias_list->value, "value1");

    add_alias(&alias_list, "name2", "value2");
    cr_assert_not_null(alias_list);
    cr_assert_str_eq(alias_list->name, "name2");
    cr_assert_str_eq(alias_list->next->name, "name1");

    add_alias(&alias_list, "name1", "new_value1");
    cr_assert_str_eq(alias_list->next->value, "new_value1");

    while (alias_list) {
        alias_t *temp = alias_list;
        alias_list = alias_list->next;
        free(temp->name);
        free(temp->value);
        free(temp);
    }
}

Test(alias, list_aliases, .init = redirect_all_stdout)
{
    alias_t *alias_list = NULL;

    add_alias(&alias_list, "name1", "value1");
    add_alias(&alias_list, "name2", "value2");
    list_aliases(alias_list);
    cr_assert_stdout_eq_str("name2\tvalue2\nname1\tvalue1\n");

    while (alias_list) {
        alias_t *temp = alias_list;
        alias_list = alias_list->next;
        free(temp->name);
        free(temp->value);
        free(temp);
    }
}

Test(alias, get_alias_value)
{
    alias_t *alias_list = NULL;

    add_alias(&alias_list, "name1", "value1");
    add_alias(&alias_list, "name2", "value2");

    const char *value = get_alias_value(alias_list, "name1");
    cr_assert_not_null(value);
    cr_assert_str_eq(value, "value1");

    value = get_alias_value(alias_list, "name2");
    cr_assert_not_null(value);
    cr_assert_str_eq(value, "value2");

    while (alias_list) {
        alias_t *temp = alias_list;
        alias_list = alias_list->next;
        free(temp->name);
        free(temp->value);
        free(temp);
    }
}

Test(alias_builtin, list_aliases_empty, .init = redirect_all_stdout)
{
    shell_context_t shell_context = {0};
    shell_context.alias_list = NULL;

    char *command[] = {"alias"};
    alias_builtin(command, 1, &shell_context);

    cr_assert_stdout_eq_str("");
}

Test(alias_builtin, add_and_list_aliases, .init = redirect_all_stdout)
{
    shell_context_t shell_context = {0};
    shell_context.alias_list = NULL;

    char *command1[] = {"alias", "name1", "value1"};
    alias_builtin(command1, 3, &shell_context);

    char *command2[] = {"alias", "name2", "value2"};
    alias_builtin(command2, 3, &shell_context);

    char *command3[] = {"alias"};
    alias_builtin(command3, 1, &shell_context);

    cr_assert_stdout_eq_str("name2\tvalue2\nname1\tvalue1\n");

    while (shell_context.alias_list) {
        alias_t *temp = shell_context.alias_list;
        shell_context.alias_list = shell_context.alias_list->next;
        free(temp->name);
        free(temp->value);
        free(temp);
    }
}

Test(alias_builtin, lookup_alias, .init = redirect_all_stdout)
{
    shell_context_t shell_context = {0};
    shell_context.alias_list = NULL;

    char *command1[] = {"alias", "name1", "value1"};
    alias_builtin(command1, 3, &shell_context);

    char *command2[] = {"alias", "name1"};
    alias_builtin(command2, 2, &shell_context);

    fflush(stdout); 
    cr_assert_stdout_eq_str("value1\n");

    while (shell_context.alias_list) {
        alias_t *temp = shell_context.alias_list;
        shell_context.alias_list = shell_context.alias_list->next;
        free(temp->name);
        free(temp->value);
        free(temp);
    }
}

Test(alias_builtin, overwrite_alias, .init = redirect_all_stdout)
{
    shell_context_t shell_context = {0};
    shell_context.alias_list = NULL;

    char *command1[] = {"alias", "name1", "value1"};
    alias_builtin(command1, 3, &shell_context);

    char *command2[] = {"alias", "name1", "new_value1"};
    alias_builtin(command2, 3, &shell_context);

    char *command3[] = {"alias"};
    alias_builtin(command3, 1, &shell_context);

    cr_assert_stdout_eq_str("name1\tnew_value1\n");

    while (shell_context.alias_list) {
        alias_t *temp = shell_context.alias_list;
        shell_context.alias_list = shell_context.alias_list->next;
        free(temp->name);
        free(temp->value);
        free(temp);
    }
}

Test(alias_builtin, invalid_usage, .init = redirect_all_stdout)
{
    shell_context_t shell_context = {0};
    shell_context.alias_list = NULL;

    char *command[] = {"alias", "name1"};
    alias_builtin(command, 2, &shell_context);

    cr_assert_stdout_eq_str("");

    while (shell_context.alias_list) {
        alias_t *temp = shell_context.alias_list;
        shell_context.alias_list = shell_context.alias_list->next;
        free(temp->name);
        free(temp->value);
        free(temp);
    }
}
