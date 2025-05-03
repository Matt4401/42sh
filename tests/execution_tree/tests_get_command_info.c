/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** test get command info
*/

#include <criterion/criterion.h>

#include "execution_tree.h"

static environment_t *env;

static void init_env(void)
{
    env = create_env();
    add_env_var(env, "PATH", "/usr/local/sbin:/usr/local/bin:/usr/bin:/usr/bin/site_perl:/usr/bin/vendor_perl:/usr/bin/core_perl:/bin:/opt/bin:/usr/bin/site_perl:/usr/bin/vendor_perl:/usr/bin/core_perl");
    add_intern_var(&env->local_variables, "path", convert_path_format("/usr/local/sbin:/usr/local/bin:/usr/bin:/usr/bin/site_perl:/usr/bin/vendor_perl:/usr/bin/core_perl:/bin:/opt/bin:/usr/bin/site_perl:/usr/bin/vendor_perl:/usr/bin/core_perl"));
}

TestSuite(get_command_info, .init=init_env);

Test(get_command_info, builtin_commands)
{
    command_info_t *info;

    info = get_command_info("cd", env);
    cr_assert_not_null(info);
    cr_assert_eq(info->command_type, BUILTIN);
    cr_assert_null(info->binary_path);

    info = get_command_info("env", env);
    cr_assert_not_null(info);
    cr_assert_eq(info->command_type, BUILTIN);
    cr_assert_null(info->binary_path);

    info = get_command_info("setenv", env);
    cr_assert_not_null(info);
    cr_assert_eq(info->command_type, BUILTIN);
    cr_assert_null(info->binary_path);

    info = get_command_info("unsetenv", env);
    cr_assert_not_null(info);
    cr_assert_eq(info->command_type, BUILTIN);
    cr_assert_null(info->binary_path);

    info = get_command_info("history", env);
    cr_assert_not_null(info);
    cr_assert_eq(info->command_type, BUILTIN);
    cr_assert_null(info->binary_path);
}

Test(get_command_info, external_commands)
{

    command_info_t *info;

    info = get_command_info("ls", env);
    cr_assert_not_null(info);
    cr_assert_eq(info->command_type, EXTERNAL);
    cr_assert_str_eq(info->binary_path, "/usr/bin/ls");

    info = get_command_info("pwd", env);
    cr_assert_not_null(info);
    cr_assert_eq(info->command_type, EXTERNAL);
    cr_assert_str_eq(info->binary_path, "/usr/bin/pwd");

    info = get_command_info("/usr/bin/touch", env);
    cr_assert_not_null(info);
    cr_assert_eq(info->command_type, EXTERNAL);
    cr_assert_str_eq(info->binary_path, "/usr/bin/touch");

    info = get_command_info("/usr/bin/chown", env);
    cr_assert_not_null(info);
    cr_assert_eq(info->command_type, EXTERNAL);
    cr_assert_str_eq(info->binary_path, "/usr/bin/chown");
}
