/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** update_local_path
*/

#include "env.h"
#include "locals_variables.h"
#include "execution_tree.h"

#include <stdlib.h>
#include <stdio.h>

void update_local_path(local_variable_t *loc_vars, char *value)
{
    local_variable_t *path_var = find_variable(loc_vars, LOCAL_PATH_VAR);

    if (path_var == NULL) {
        add_intern_var(&loc_vars, LOCAL_PATH_VAR, value);
    } else {
        update_variable(path_var, value, NULL);
    }
}
