/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** shell_loop_tests
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <unistd.h>
#include <string.h>
#include "shell_loop.h"
#include "shell_context.h"
#include "signal_messages.h"
#include <termios.h>
#include <signal.h>
#include <unistd.h>


static void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(shell_loop, test_empty_command_with_whitespace)
{
    cr_assert(is_empty_command("   \t\n"), 
        "Command with only whitespace should be considered empty");
}

Test(shell_loop, test_empty_command_empty_string)
{
    cr_assert(is_empty_command(""), 
        "Empty string should be considered empty command");
}

Test(shell_loop, test_empty_command_only_tabs)
{
    cr_assert(is_empty_command("\t\t  "), 
        "Command with only tabs and spaces should be considered empty");
}

Test(shell_loop, test_non_empty_command_simple)
{
    cr_assert_not(is_empty_command("ls"), 
        "Simple command should not be considered empty");
}

Test(shell_loop, test_non_empty_command_with_whitespace)
{
    cr_assert_not(is_empty_command("  ls  "), 
        "Command with surrounding whitespace should not be considered empty");
}

Test(shell_loop, test_non_empty_command_with_tab_and_newline)
{
    cr_assert_not(is_empty_command("\techo hello\n"), 
        "Command with tab prefix and newline should not be considered empty");
}

Test(shell_loop, test_non_interactive_mode, .init = redirect_all_std)
{
    shell_context_t context = {0};
    FILE *tmp = tmpfile();
    int old_stdin = dup(STDIN_FILENO);

    fputs("ls\necho test\nexit\n", tmp);
    fseek(tmp, 0, SEEK_SET);
    dup2(fileno(tmp), STDIN_FILENO);

    int result = handle_non_interactive_mode(&context);

    dup2(old_stdin, STDIN_FILENO);
    fclose(tmp);
    close(old_stdin);

    cr_assert_eq(result, context.last_exit_status);
}

Test(shell_loop, test_shell_loop_exit, .init = redirect_all_std)
{
    shell_context_t context = {0};
    FILE *tmp = tmpfile();
    int old_stdin = dup(STDIN_FILENO);

    fputs("exit\n", tmp);
    fseek(tmp, 0, SEEK_SET);
    dup2(fileno(tmp), STDIN_FILENO);

    int result = shell_loop(&context);

    dup2(old_stdin, STDIN_FILENO);
    fclose(tmp);
    close(old_stdin);

    cr_assert_eq(result, context.last_exit_status);
}

Test(shell_loop, test_empty_input_handling, .init = redirect_all_std)
{
    shell_context_t context = {0};
    FILE *tmp = tmpfile();
    int old_stdin = dup(STDIN_FILENO);

    fputs("\n   \t\n  \nexit\n", tmp);
    fseek(tmp, 0, SEEK_SET);
    dup2(fileno(tmp), STDIN_FILENO);

    int result = shell_loop(&context);

    dup2(old_stdin, STDIN_FILENO);
    fclose(tmp);
    close(old_stdin);

    cr_assert_eq(result, context.last_exit_status);
}

Test(shell_loop, test_sigint_handling, .signal = SIGINT)
{
    raise(SIGINT);
    cr_assert_fail("SIGINT should have been caught");
}

Test(shell_loop, test_raw_mode)
{
    struct termios old_term;
    tcgetattr(STDIN_FILENO, &old_term);
    
    enable_raw_mode();
    struct termios new_term;
    tcgetattr(STDIN_FILENO, &new_term);
    disable_raw_mode();
    tcgetattr(STDIN_FILENO, &new_term);
    cr_assert_eq(old_term.c_lflag & ECHO, new_term.c_lflag & ECHO);
}

Test(shell_loop, test_invalid_command, .init = redirect_all_std)
{
    shell_context_t context = {0};
    FILE *tmp = tmpfile();
    int old_stdin = dup(STDIN_FILENO);

    fputs("invalidcommand\nexit\n", tmp);
    fseek(tmp, 0, SEEK_SET);
    dup2(fileno(tmp), STDIN_FILENO);

    int result = shell_loop(&context);
    result++;
    dup2(old_stdin, STDIN_FILENO);
    fclose(tmp);
    close(old_stdin);

    cr_assert_neq(context.last_exit_status, 0);
}

Test(shell_loop, test_command_with_error, .init = redirect_all_std)
{
    shell_context_t context = {0};
    FILE *tmp = tmpfile();
    int old_stdin = dup(STDIN_FILENO);

    fputs("cd /nonexistent\nexit\n", tmp);
    fseek(tmp, 0, SEEK_SET);
    dup2(fileno(tmp), STDIN_FILENO);

    int result = shell_loop(&context);
    result++;
    dup2(old_stdin, STDIN_FILENO);
    fclose(tmp);
    close(old_stdin);

    cr_assert_neq(context.last_exit_status, 0);
}

Test(shell_loop, test_line_continuation, .init = redirect_all_std)
{
    shell_context_t context = {0};
    FILE *tmp = tmpfile();
    int old_stdin = dup(STDIN_FILENO);

    fputs("echo hello \\\nworld\nexit\n", tmp);
    fseek(tmp, 0, SEEK_SET);
    dup2(fileno(tmp), STDIN_FILENO);

    int result = shell_loop(&context);
    result++;
    dup2(old_stdin, STDIN_FILENO);
    fclose(tmp);
    close(old_stdin);

    cr_assert_eq(result, 2);
}

Test(shell_loop, test_memory_allocation_error, .init = redirect_all_std)
{
    shell_context_t context = {0};
    FILE *tmp = tmpfile();
    int old_stdin = dup(STDIN_FILENO);

    for (int i = 0; i < 1000; i++) {
        fputs("echo very_long_command_", tmp);
    }
    fputs("\nexit\n", tmp);
    fseek(tmp, 0, SEEK_SET);
    dup2(fileno(tmp), STDIN_FILENO);

    int result = shell_loop(&context);
    result++;
    dup2(old_stdin, STDIN_FILENO);
    fclose(tmp);
    close(old_stdin);

    cr_assert_neq(result, 0);
}

Test(shell_loop, test_pipe_handling, .init = redirect_all_std)
{
    shell_context_t context = {0};
    FILE *tmp = tmpfile();
    int old_stdin = dup(STDIN_FILENO);

    fputs("echo hello | grep hello\nexit\n", tmp);
    fseek(tmp, 0, SEEK_SET);
    dup2(fileno(tmp), STDIN_FILENO);

    int result = shell_loop(&context);
    result++;
    dup2(old_stdin, STDIN_FILENO);
    fclose(tmp);
    close(old_stdin);

    cr_assert_eq(result, 2);
}
