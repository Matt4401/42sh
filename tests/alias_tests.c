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
#include "alias.h"

void redirect_all_stdout(void)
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
    cr_assert_stdout_eq_str("name2='value2'\nname1='value1'\n");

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

    value = get_alias_value(alias_list, "nonexistent");
    cr_assert_null(value);

    while (alias_list) {
        alias_t *temp = alias_list;
        alias_list = alias_list->next;
        free(temp->name);
        free(temp->value);
        free(temp);
    }
}