/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** tests for globbings
*/
#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "command_formatting.h"
#include "globbings.h"

Test(matches_question_mark, valid_cases)
{
    cr_assert(matches_question_mark("file", "f?le"));
    cr_assert(matches_question_mark("test", "t?st"));
    cr_assert(matches_question_mark("abcd", "a?c?"));
}

Test(matches_question_mark, invalid_cases)
{
    cr_assert_not(matches_question_mark("file", "f?les"));
    cr_assert_not(matches_question_mark("test", "t??"));
    cr_assert_not(matches_question_mark("abcd", "a?c"));
}

Test(read_matching_files, match_files_in_directory)
{
    DIR *dir = opendir(".");
    question_mark_t *list;

    cr_assert_not_null(dir);
    list = read_matching_files(dir, "t?st");
    closedir(dir);
    cr_assert_not_null(list);
    free(list);
}

Test(matches_question_mark, complex_patterns)
{
    cr_assert(matches_question_mark("file123", "f?le1??"));
    cr_assert(matches_question_mark("abc_def", "a?c_d?f"));
    cr_assert_not(matches_question_mark("file123", "f?le12??"));
    cr_assert_not(matches_question_mark("abc_def", "a?c_d???"));
}

Test(add_to_matching_list, add_multiple_nodes_and_verify_order)
{
    question_mark_t list;

    add_to_matching_list(&list, "file1");
    add_to_matching_list(&list, "file2");
    add_to_matching_list(&list, "file3");

    cr_assert_not_null(list.head);
    cr_assert_str_eq(list.head->filename, "file3");
    cr_assert_str_eq(list.head->next->filename, "file2");
    cr_assert_str_eq(list.head->next->next->filename, "file1");
}

Test(add_to_matching_list, add_single_node)
{
    question_mark_t list;

    add_to_matching_list(&list, "file1");

    cr_assert_not_null(list.head);
    cr_assert_str_eq(list.head->filename, "file1");
}

Test(handle_question_mark, convert_list_to_array)
{
    question_mark_t *list = malloc(sizeof(question_mark_t));
    char **result;
    int count;

    add_to_matching_list(list, "file1");
    add_to_matching_list(list, "file2");
    add_to_matching_list(list, "file3");

    result = convert_list_to_array(list, &count, ".");

    cr_assert_not_null(result);
    cr_assert_str_eq(result[0], "file1");
    cr_assert_str_eq(result[1], "file2");
    cr_assert_str_eq(result[2], "file3");
    cr_assert_null(result[3]);
}

Test(handle_question_mark, convert_list_to_array_with_path)
{
    question_mark_t *list = malloc(sizeof(question_mark_t));
    char **result;
    int count;

    add_to_matching_list(list, "file1");
    add_to_matching_list(list, "file2");

    result = convert_list_to_array(list, &count, "/path/to/dir");

    cr_assert_not_null(result);
    cr_assert_str_eq(result[0], "/path/to/dir/file1");
    cr_assert_str_eq(result[1], "/path/to/dir/file2");
}

Test(handle_question_mark, file_not_null)
{
    char **result = handle_question_mark("t??ts", NULL);

    cr_assert_not_null(result);
    free(result);
}
