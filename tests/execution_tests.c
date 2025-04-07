/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** execution tests
*/

#include <criterion/criterion.h>

#include "env.h"
#include "execution_tree.h"

// get_binary() TESTS

environment_t *env;

void env_init(void)
{
    env = malloc(sizeof(environment_t));
    env->nb_var = 1;
    *env->variables = malloc(sizeof(env_var_t));
    (*env->variables)->var = "PATH";
    (*env->variables)->value = "/usr/local/sbin:/usr/local/bin:/usr/bin:/usr/bin/site_perl:/usr/bin/vendor_perl:/usr/bin/core_perl";
    (*env->variables)->next = NULL;
}

Test(is_path, empty_string)
{
    cr_assert_not(is_path(""));
}

Test(is_path, slash_at_beginning)
{
    cr_assert(is_path("/home"));
}

Test(is_path, slash_at_end)
{
    cr_assert(is_path("../"));
}

Test(is_path, slash_in_midde)
{
    cr_assert(is_path("../.."));
}

Test(is_path, no_slash)
{
    cr_assert_not(is_path("file"));
}

Test(is_path, null_string)
{
    cr_assert_not(is_path(NULL));
}
