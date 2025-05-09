/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** get_signal_message_tests
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "signal_messages.h"
#include "signal.h"

Test(signal_messages, test_sigabort)
{
    cr_assert_str_eq(get_signal_message(SIGABRT), "Abort");
}

Test(signal_messages, test_sigalrm)
{
    cr_assert_str_eq(get_signal_message(SIGALRM), "Alarm clock");
}

Test(signal_messages, test_sigbus)
{
    cr_assert_str_eq(get_signal_message(SIGBUS), "Bus error");
}

Test(signal_messages, test_sigchld)
{
    cr_assert_str_eq(get_signal_message(SIGCHLD), "Child exited");
}

Test(signal_messages, test_sigcont)
{
    cr_assert_str_eq(get_signal_message(SIGCONT), "Continued");
}

Test(signal_messages, test_sigfpe)
{
    cr_assert_str_eq(get_signal_message(SIGFPE), "Floating exception");
}

Test(signal_messages, test_sighup)
{
    cr_assert_str_eq(get_signal_message(SIGHUP), "Hangup");
}

Test(signal_messages, test_sigill)
{
    cr_assert_str_eq(get_signal_message(SIGILL), "Illegal instruction");
}

Test(signal_messages, test_sigint)
{
    cr_assert_str_eq(get_signal_message(SIGINT), "Interrupt");
}

Test(signal_messages, test_sigkill)
{
    cr_assert_str_eq(get_signal_message(SIGKILL), "Killed");
}

Test(signal_messages, test_sigpipe)
{
    cr_assert_str_eq(get_signal_message(SIGPIPE), "Broken pipe");
}

Test(signal_messages, test_sigquit)
{
    cr_assert_str_eq(get_signal_message(SIGQUIT), "Quit");
}

Test(signal_messages, test_sigsegv)
{
    cr_assert_str_eq(get_signal_message(SIGSEGV), "Segmentation fault");
}


Test(signal_messages, test_sigterm)
{
    cr_assert_str_eq(get_signal_message(SIGTERM), "Terminated");
}

Test(signal_messages, test_sigtrap)
{
    cr_assert_str_eq(get_signal_message(SIGTRAP), "Trace/BPT trap");
}

Test(signal_messages, test_invalid_signal)
{
    cr_assert_str_eq(get_signal_message(0), "");
    cr_assert_str_eq(get_signal_message(NB_SIGNALS), "");
    cr_assert_str_eq(get_signal_message(99), "");
}