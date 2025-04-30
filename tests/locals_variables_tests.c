/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** locals_variables
*/

#include <criterion/criterion.h>

#include "env.h"
#include "builtin_commands.h"

#include <criterion/criterion.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

Test(create_var, basic)
{
    local_variable_t *var = create_var("USER", "john");
    cr_assert_not_null(var);
    cr_assert_str_eq(var->name, "USER");
    cr_assert_str_eq(var->value, "john");
    cr_assert_null(var->next);
    free(var->name);
    free(var->value);
    free(var);
}

Test(add_intern_var, add_two_vars)
{
    local_variable_t *head = NULL;
    add_intern_var(&head, "A", "1");
    add_intern_var(&head, "B", "2");

    cr_assert_str_eq(head->name, "A");
    cr_assert_str_eq(head->value, "1");
    cr_assert_str_eq(head->next->name, "B");
    cr_assert_str_eq(head->next->value, "2");

    free(head->next->name);
    free(head->next->value);
    free(head->next);
    free(head->name);
    free(head->value);
    free(head);
}

Test(extract_name, with_equal)
{
    char *name = extract_name("VAR=value");
    cr_assert_str_eq(name, "VAR");
    free(name);
}

Test(extract_name, without_equal)
{
    char *name = extract_name("VARONLY");
    cr_assert_str_eq(name, "VARONLY");
    free(name);
}

Test(extract_value, with_equal)
{
    char *value = extract_value("VAR=hello");
    cr_assert_str_eq(value, "hello");
    free(value);
}

Test(extract_value, without_equal)
{
    char *value = extract_value("VARONLY");
    cr_assert_null(value);
}

Test(update_variable, change_value)
{
    local_variable_t *var = create_var("X", "old");
    update_variable(var, "new");
    cr_assert_str_eq(var->value, "new");
    free(var->name);
    free(var->value);
    free(var);
}

Test(find_variable, find_existing)
{
    local_variable_t *head = NULL;
    add_intern_var(&head, "FOO", "bar");
    local_variable_t *found = find_variable(head, "FOO");
    cr_assert_not_null(found);
    cr_assert_str_eq(found->value, "bar");

    free(head->name);
    free(head->value);
    free(head);
}

Test(insert_var_sorted, alphabetical_order)
{
    local_variable_t *head = NULL;
    insert_var_sorted(&head, create_var("B", "2"));
    insert_var_sorted(&head, create_var("A", "1"));
    insert_var_sorted(&head, create_var("C", "3"));

    cr_assert_str_eq(head->name, "A");
    cr_assert_str_eq(head->next->name, "B");
    cr_assert_str_eq(head->next->next->name, "C");

    local_variable_t *tmp = head;
    while (tmp) {
        local_variable_t *next = tmp->next;
        free(tmp->name);
        free(tmp->value);
        free(tmp);
        tmp = next;
    }
}

Test(add_or_update_var, add_and_update)
{
    environment_t env = {0};
    add_or_update_var(&env, "KEY=first");
    cr_assert_str_eq(env.local_variables->name, "KEY");
    cr_assert_str_eq(env.local_variables->value, "first");

    add_or_update_var(&env, "KEY=second");
    cr_assert_str_eq(env.local_variables->value, "second");

    free(env.local_variables->name);
    free(env.local_variables->value);
    free(env.local_variables);
}

Test(set_function, set_and_print)
{
    environment_t env = {0};
    char *args[] = { "set", "FOO=bar", "HELLO=world" };
    int result = set_function(args, 3, &env, NULL);

    cr_assert_eq(result, 0);
    cr_assert_str_eq(env.local_variables->name, "FOO");
    cr_assert_str_eq(env.local_variables->next->name, "HELLO");

    local_variable_t *tmp = env.local_variables;
    while (tmp) {
        local_variable_t *next = tmp->next;
        free(tmp->name);
        free(tmp->value);
        free(tmp);
        tmp = next;
    }
}
