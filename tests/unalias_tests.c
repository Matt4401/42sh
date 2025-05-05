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