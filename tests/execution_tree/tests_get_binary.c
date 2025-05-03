/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** test get command info
*/

#include <criterion/criterion.h>
#include <execution_tree.h>

#include "env.h"

static environment_t *env;

static void init_env(void)
{
    env = create_env();
    add_env_var(env, "PATH", "/usr/local/sbin:/usr/local/bin:/usr/bin");
    add_intern_var(&env->local_variables, "path", convert_path_format("/usr/local/sbin:/usr/local/bin:/usr/bin"));

}

TestSuite(get_binary, .init=init_env);

Test(get_binary, valid_cases)
{
    cr_assert_str_eq(get_binary("ls", env), "/usr/bin/ls");
    cr_assert_str_eq(get_binary("pwd", env), "/usr/bin/pwd");
    cr_assert_str_eq(get_binary("grep", env), "/usr/bin/grep");
    cr_assert_str_eq(get_binary("chown", env), "/usr/bin/chown");
}

Test(get_binary, invalid_cases)
{
    cr_assert_null(get_binary("cd", env));
    cr_assert_null(get_binary("setenv", env));
    cr_assert_null(get_binary("unsetenv", env));
    cr_assert_null(get_binary("history", env));
}
