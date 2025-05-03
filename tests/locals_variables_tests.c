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
    update_variable(var, "new", NULL);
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

Test(unset_function, unset_and_check)
{
    environment_t env = {0};
    char *args[] = { "set", "FOO=bar", "HELLO=world" };
    set_function(args, 3, &env, NULL);

    char *unset_args[] = { "unset", "FOO" };
    int result = unset_function(unset_args, 2, &env, NULL);

    cr_assert_eq(result, 0);
    cr_assert_null(find_variable(env.local_variables, "FOO"));
    cr_assert_not_null(find_variable(env.local_variables, "HELLO"));

    local_variable_t *tmp = env.local_variables;
    while (tmp) {
        local_variable_t *next = tmp->next;
        free(tmp->name);
        free(tmp->value);
        free(tmp);
        tmp = next;
    }
}

Test(unset_function, unset_nonexistent)
{
    environment_t env = {0};
    char *args[] = { "set", "FOO=bar" };
    set_function(args, 2, &env, NULL);

    char *unset_args[] = { "unset", "NONEXISTENT" };
    int result = unset_function(unset_args, 2, &env, NULL);

    cr_assert_eq(result, 0);
    cr_assert_not_null(find_variable(env.local_variables, "FOO"));

    local_variable_t *tmp = env.local_variables;
    while (tmp) {
        local_variable_t *next = tmp->next;
        free(tmp->name);
        free(tmp->value);
        free(tmp);
        tmp = next;
    }
}

#include <criterion/redirect.h>

static void redirect_stderr(void)
{
    cr_redirect_stderr();
}

Test(unset_function, too_few_args, .init = redirect_stderr)
{
    char *args[] = {"unset", NULL};
    environment_t env = {0};
    history_t history = {0};
    int result = unset_function(args, 1, &env, &history);
    
    cr_assert_eq(result, EXIT_FAILURE);
    cr_assert_stderr_eq_str("unset: Too few arguments.\n");
}

Test(unset_function, delete_non_existent_var)
{
    char *args[] = {"unset", "non_existent", NULL};
    environment_t env = {0};
    history_t history = {0};
    int result = unset_function(args, 2, &env, &history);

    cr_assert_eq(result, EXIT_SUCCESS);
}

Test(unset_function, delete_first_var)
{
    char *args[] = {"unset", "TEST_VAR", NULL};
    environment_t env = {0};
    history_t history = {0};
    local_variable_t *var = malloc(sizeof(local_variable_t));

    var->name = strdup("TEST_VAR");
    var->value = strdup("test_value");
    var->next = NULL;
    env.local_variables = var;

    int result = unset_function(args, 2, &env, &history);

    cr_assert_eq(result, EXIT_SUCCESS);
    cr_assert_null(env.local_variables);
}

Test(unset_function, delete_middle_var)
{
    char *args[] = {"unset", "VAR2", NULL};
    environment_t env = {0};
    history_t history = {0};
    local_variable_t *var1 = malloc(sizeof(local_variable_t));
    local_variable_t *var2 = malloc(sizeof(local_variable_t));
    local_variable_t *var3 = malloc(sizeof(local_variable_t));

    var1->name = strdup("VAR1");
    var1->value = strdup("val1");
    var2->name = strdup("VAR2");
    var2->value = strdup("val2");
    var3->name = strdup("VAR3");
    var3->value = strdup("val3");
    var1->next = var2;
    var2->next = var3;
    var3->next = NULL;
    env.local_variables = var1;

    int result = unset_function(args, 2, &env, &history);

    cr_assert_eq(result, EXIT_SUCCESS);
    cr_assert_str_eq(env.local_variables->name, "VAR1");
    cr_assert_str_eq(env.local_variables->next->name, "VAR3");
}
