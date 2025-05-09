/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for update_local_path function
*/

#include <criterion/criterion.h>
#include <stdlib.h>
#include <string.h>
#include "locals_variables.h"
#include "execution_tree.h"

static local_variable_t *create_local_variable(const char *name, const char *value)
{
    local_variable_t *var = malloc(sizeof(local_variable_t));
    var->name = strdup(name);
    var->value = value ? strdup(value) : NULL;
    var->next = NULL;
    return var;
}

static void free_local_variables(local_variable_t *head)
{
    local_variable_t *current = head;
    local_variable_t *next;

    while (current != NULL) {
        next = current->next;
        free(current->name);
        free(current->value);
        free(current);
        current = next;
    }
}

Test(update_local_path, update_existing_path_variable)
{
    local_variable_t *loc_vars = create_local_variable(LOCAL_PATH_VAR, "/old/path");

    update_local_path(loc_vars, "/new/path");

    cr_assert_not_null(loc_vars, "Expected LOCAL_PATH variable to exist");
    cr_assert_str_eq(loc_vars->name, LOCAL_PATH_VAR, "Expected variable name to be LOCAL_PATH");
    cr_assert_str_eq(loc_vars->value, "/new/path", "Expected LOCAL_PATH value to be updated to '/new/path'");

    free_local_variables(loc_vars);
}

Test(update_local_path, update_to_null_value)
{
    local_variable_t *loc_vars = create_local_variable(LOCAL_PATH_VAR, "/old/path");

    update_local_path(loc_vars, NULL);

    cr_assert_not_null(loc_vars, "Expected LOCAL_PATH variable to exist");
    cr_assert_str_eq(loc_vars->name, LOCAL_PATH_VAR, "Expected variable name to be LOCAL_PATH");
    cr_assert_null(loc_vars->value, "Expected LOCAL_PATH value to be updated to NULL");

    free_local_variables(loc_vars);
}
