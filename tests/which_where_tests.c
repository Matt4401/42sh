/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** which_where_tests
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "alias.h"
#include "shell_context.h"
#include "builtin_commands.h"

void redirect_all_stdout(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(where_which, test_no_arguments, .init = redirect_all_stdout)
{
    char *args[] = {"where"};
    shell_context_t context = {0};
    
    int result = generic_where_which(args, 1, &context, 0);
    cr_assert_eq(result, 1);
    cr_assert_stderr_eq_str("where: Too few arguments.\n");
}

Test(where_which, test_builtin_command_where, .init = redirect_all_stdout)
{
    char *args[] = {"where", "cd"};
    shell_context_t context = {0};
    
    int result = generic_where_which(args, 2, &context, 0);
    cr_assert_eq(result, 0);
}

Test(where_which, test_builtin_command_which, .init = redirect_all_stdout)
{
    char *args[] = {"which", "cd"};
    shell_context_t context = {0};
    
    int result = generic_where_which(args, 2, &context, 1);
    cr_assert_eq(result, 0);
}

Test(where_which, test_command_not_found, .init = redirect_all_stdout)
{
    char *args[] = {"which", "nonexistent_command"};
    shell_context_t context = {0};
    
    int result = generic_where_which(args, 2, &context, 1);
    cr_assert_eq(result, 1);
    cr_assert_stderr_eq_str("nonexistent_command: Command not found.\n");
}

Test(where_which, test_with_alias, .init = redirect_all_stdout)
{
    char *args[] = {"where", "ll"};
    alias_t alias = {
        .name = "ll",
        .value = "ls -l",
        .next = NULL
    };
    shell_context_t context = {
        .alias_list = &alias
    };
    
    int result = generic_where_which(args, 2, &context, 0);
    cr_assert_eq(result, 0);
}

Test(where_which, test_executable_in_path, .init = redirect_all_stdout)
{
    char *args[] = {"where", "ls"};
    shell_context_t context = {0};
    setenv("PATH", "/bin:/usr/bin", 1);
    
    int result = generic_where_which(args, 2, &context, 0);
    cr_assert_eq(result, 0);
}

Test(where_which, test_check_executable, .init = redirect_all_stdout)
{
    cr_assert_eq(check_executable("ls", 1), 1);
    cr_assert_eq(check_executable("nonexistentcommand123", 1), 0);
}

Test(where_which, test_generic_where_which_no_args)
{
    char *args[] = {"where"};
    shell_context_t context = {0};
    
    cr_assert_eq(generic_where_which(args, 1, &context, 0), 1);
}

Test(where_which, test_generic_which_with_builtin, .init = redirect_all_stdout)
{
    char *args[] = {"which", "cd"};
    shell_context_t context = {0};
    
    cr_assert_eq(generic_where_which(args, 2, &context, 1), 0);
}

Test(where_which, test_process_command_not_found, .init = redirect_all_stdout)
{
    shell_context_t context = {0};
    int return_status = 0;
    
    cr_assert_eq(process_command("nonexistentcommand123", &context, 1, &return_status), 0);
    cr_assert_eq(return_status, 1);
}

Test(where_which, test_check_executable_in_path, .init = redirect_all_stdout)
{
    char *args[] = {"which", "ls"};
    shell_context_t context = {0};
    
    cr_assert_eq(generic_where_which(args, 2, &context, 1), 0);
}

Test(where_which, test_alias_check, .init = redirect_all_stdout)
{
    alias_t *alias_list = NULL;
    add_alias(&alias_list, "ll", "ls -l");
    shell_context_t context = {.alias_list = alias_list};
    char *args[] = {"where", "ll"};
    
    cr_assert_eq(generic_where_which(args, 2, &context, 0), 0);
}

Test(where_which, test_where_multiple_locations, .init = redirect_all_stdout)
{
    char *args[] = {"where", "ls"};
    shell_context_t context = {0};
    
    cr_assert_eq(generic_where_which(args, 2, &context, 0), 0);
}
