/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** all_tests
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "line_edition.h"

static void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(input_edition, test_delete_character)
{
    char input[256] = "Hello World";
    int length = 11;
    int cursor_pos = 5;

    delete_character(input, &length, &cursor_pos);
    cr_assert_eq(cursor_pos, 4);
    cr_assert_eq(length, 10);
}

Test(input_edition, test_insert_character)
{
    char input[256] = "Hello";
    int length = 5;
    int cursor_pos = 5;

    insert_character(input, &length, &cursor_pos, 'o');
    cr_assert_str_eq(input, "Helloo");
    cr_assert_eq(cursor_pos, 6);
    cr_assert_eq(length, 6);
}

Test(cursor_movement, test_move_cursor_to_start)
{
    int cursor_pos = 10;

    move_cursor_to_start(&cursor_pos);
    cr_assert_eq(cursor_pos, 0);
}

Test(cursor_movement, test_move_cursor_to_end)
{
    int cursor_pos = 0;
    int length = 10;

    move_cursor_to_end(&cursor_pos, length);
    cr_assert_eq(cursor_pos, length);
}

Test(autocomplete, test_get_paths_from_env)
{
    int path_count = 0;
    char **paths = get_paths_from_env(&path_count);

    cr_assert_not_null(paths);
    cr_assert_gt(path_count, 0);

    for (int i = 0; i < path_count; i++) {
        free(paths[i]);
    }
    free(paths);
}

Test(autocomplete, test_match_exists)
{
    const char *matches[] = {"test1", "test2", "test3"};
    int match_count = 3;

    cr_assert_eq(match_exists((char **)matches, match_count, "test1"), true,
        "Should find existing match");
    cr_assert_eq(match_exists((char **)matches, match_count, "test4"), false,
        "Should not find non-existing match");
}

Test(autocomplete, test_handle_single_match, .init = redirect_all_std)
{
    char input[256] = "ls";
    int length = 2;
    int cursor_pos = 2;
    bool last_was_tab = false;
    autocomplete_context_t ctx = {
        .input = input,
        .length = &length,
        .cursor_pos = &cursor_pos,
        .last_was_tab = &last_was_tab
    };

    handle_single_match(&ctx, "ls-l", 0);
    cr_assert_str_eq(input, "ls-l");
    cr_assert_eq(*ctx.cursor_pos, 4);
}

Test(process_input, test_handle_newline, .init = redirect_all_std)
{
    char input[256] = "test command";
    int length = 12;
    char c = '\n';

    bool result = handle_newline(input, &length, c);
    cr_assert_eq(result, true, "Newline should return true");
    cr_assert_stdout_eq_str("\n", "Newline should be printed");
}

Test(process_input, test_handle_printable_character, .init = redirect_all_std)
{
    char input[256] = "Hello";
    int length = 5;
    int cursor_pos = 5;

    handle_printable_character(input, &length, &cursor_pos, 'a');
    cr_assert_str_eq(input, "Helloa", "Character should be inserted");
    cr_assert_eq(length, 6, "Length should be incremented");
    cr_assert_eq(cursor_pos, 6, "Cursor should move forward");
}

Test(process_input, test_handle_ctrl_d_empty, .init = redirect_all_std)
{
    char input[256] = "";
    int length = 0;
    int cursor_pos = 0;

    handle_ctrl_d(input, &length, &cursor_pos);
    cr_assert_stdout_eq_str("exit\n", "Should print exit message");
}

Test(process_input, test_handle_ctrl_d_with_content, .init = redirect_all_std)
{
    char input[256] = "Hello";
    int length = 5;
    int cursor_pos = 5;

    handle_ctrl_d(input, &length, &cursor_pos);
    cr_assert_eq(length, 4, "Length should decrease");
}

Test(process_input, test_handle_ctrl_k, .init = redirect_all_std)
{
    char input[256] = "Hello World";
    int length = 11;
    int cursor_pos = 5;

    handle_ctrl_k(input, &length, &cursor_pos);
    cr_assert_str_eq(input, "Hello", "Should delete from cursor to end");
    cr_assert_eq(length, 5, "Length should be updated");
}

Test(process_input, test_handle_ctrl_u, .init = redirect_all_std)
{
    char input[256] = "Hello World";
    int length = 11;
    int cursor_pos = 5;

    handle_ctrl_u(input, &length, &cursor_pos);
    cr_assert_str_eq(input, " World");
    cr_assert_eq(length, 6);
    cr_assert_eq(cursor_pos, 0);
}

Test(process_input, test_handle_ctrl_w)
{
    char input[256] = "Hello World Test";
    int length = 15;
    int cursor_pos = 15;

    handle_ctrl_w(input, &length, &cursor_pos);
    cr_assert_str_eq(input, "Hello World ", "Expected %s", input);
}

Test(process_input, test_handle_special_character_tab, .init = redirect_all_std)
{
    char input[256] = "ls ";
    int length = 3;
    int cursor_pos = 3;
    bool last_was_tab = false;
    autocomplete_context_t ctx = {
        .input = input,
        .length = &length,
        .cursor_pos = &cursor_pos,
        .last_was_tab = &last_was_tab,
        .paths = NULL,
        .path_count = 0,
        .matches = NULL,
        .match_count = 0
    };

    handle_special_character(&ctx, '\t');
    cr_assert_eq(last_was_tab, true, "Should set last_was_tab flag");
}

