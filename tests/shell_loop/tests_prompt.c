/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** tests_prompt
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <pwd.h>
#include <unistd.h>
#include <limits.h>
#include "shell_loop.h"

static void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(prompt, test_format_cwd_with_home, .init = redirect_all_std)
{
    char cwd[PATH_MAX] = "/home/testuser/documents";
    const char *home_dir = "/home/testuser";

    format_cwd(cwd, home_dir);
    cr_assert_str_eq(cwd, "~/documents", 
        "Path should be shortened with ~ for home directory");
}

Test(prompt, test_format_cwd_without_home, .init = redirect_all_std)
{
    char cwd[PATH_MAX] = "/usr/local/bin";
    const char *home_dir = "/home/testuser";

    format_cwd(cwd, home_dir);
    cr_assert_str_eq(cwd, "/usr/local/bin", 
        "Path should remain unchanged when not in home directory");
}

Test(prompt, test_format_cwd_null_home, .init = redirect_all_std)
{
    char cwd[PATH_MAX] = "/usr/local/bin";
    const char *home_dir = NULL;

    format_cwd(cwd, home_dir);
    cr_assert_str_eq(cwd, "/usr/local/bin", 
        "Path should remain unchanged when home directory is NULL");
}

Test(prompt, test_display_prompt_regular_user, .init = redirect_all_std)
{
    const char *username = "testuser";
    const char *hostname = "testhost";
    const char *cwd = "~/documents";

    display_prompt(username, hostname, cwd);
    cr_assert_stdout_neq_str("\e[33m42sh\e[0m - \e[32mtestuser@testhost\e[0m:"
        "\e[34m~/documents\e[0m$> ",);
}

Test(prompt, test_display_prompt_root, .init = redirect_all_std)
{
    const char *username = "root";
    const char *hostname = "testhost";
    const char *cwd = "/root";
    
    setuid(0);
    display_prompt(username, hostname, cwd);
    cr_assert_stdout_neq_str("\e[33m42sh\e[0m - \e[32mroot@testhost\e[0m:"
        "\e[34m/root\e[0m# ",);
}

Test(prompt, test_generate_command_prompt_unknown_values, .init = redirect_all_std)
{
    generate_command_prompt();
    
    cr_assert_stdout_eq_str("");
}

Test(prompt, test_non_tty_prompt, .init = redirect_all_std)
{
    const char *username = "testuser";
    const char *hostname = "testhost";
    const char *cwd = "~/documents";
    int old_stdout = dup(STDOUT_FILENO);
    
    FILE *tmp = tmpfile();
    dup2(fileno(tmp), STDOUT_FILENO);
    display_prompt(username, hostname, cwd);
    fflush(stdout);
    dup2(old_stdout, STDOUT_FILENO);
    fclose(tmp);
    close(old_stdout);    
    cr_assert_stdout_eq_str("",);
}

Test(prompt, test_long_paths, .init = redirect_all_std)
{
    char long_cwd[PATH_MAX];
    memset(long_cwd, 'a', PATH_MAX - 1);
    long_cwd[PATH_MAX - 1] = '\0';
    const char *username = "testuser";
    const char *hostname = "testhost";

    display_prompt(username, hostname, long_cwd);
    cr_assert_stdout_eq_str("");
}
