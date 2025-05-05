/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** tests for globbings
*/
#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "command_tokenizing.h"
#include "globbings.h"

static void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(handle_globbings, question_mark_at_beginning, .init = redirect_all_std)
{
    char **result = handle_globbings("?ests", "no_command", false);

    if (result != NULL) {
        cr_assert_str_eq(result[0], "tests");
        free(result);
    }
}

Test(handle_globbings, multiple_question_marks, .init = redirect_all_std)
{
    char **result = handle_globbings("??sts", "ls", false);

    if (result != NULL) {
        cr_assert_str_eq(result[0], "tests");
        free(result);
    }
}

Test(handle_globbings, question_mark_sequence, .init = redirect_all_std)
{
    char **result = handle_globbings("?????", NULL, false);

    if (result != NULL) {
        cr_assert_str_eq(result[0], "build");
        free(result);
    }
}

Test(handle_globbings, path_question_mark, .init = redirect_all_std)
{
    char **result = handle_globbings("include/????", NULL, false);

    cr_assert_str_eq(result[0], "include/my.h");
}

Test(handle_globbings, complex_command, .init = redirect_all_std)
{
    char **result = handle_globbings("s??", "echo coucou; ls s??", false);

    if (result != NULL) {
        cr_assert_str_eq(result[0], "src");
        free(result);
    }
}

Test(handle_globbings, no_match, .init = redirect_all_std)
{
    char **result = handle_globbings("zsedf", NULL, false);

    cr_assert_null(result);
}

Test(handle_globbings, empty_pattern, .init = redirect_all_std)
{
    char **result = handle_globbings("?????zefc", "ls", false);

    cr_assert_null(result);
}

Test(handle_globbings, dollar_question, .init = redirect_all_std)
{
    char **result = handle_globbings("$?", NULL, false);

    cr_assert_null(result);
}

Test(handle_globbings, no_match_complex_pattern, .init = redirect_all_std)
{
    char **result = handle_globbings("???", "ls", false);
    cr_assert_str_eq(result[0], "lib");
    cr_assert_str_eq(result[1], "src");
}