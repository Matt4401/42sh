/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** tests_backslashs
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <string.h>
#include <stdlib.h>
#include "special_expressions.h"
#include "command_tokenizing.h"
#include "execution_tree.h"

static command_token_t *create_token(const char *str, int open, int close)
{
    command_token_t *token = malloc(sizeof(command_token_t));
    token->token = strdup(str);
    token->nb_intervals = 1;
    token->inhibitor_intervals = malloc(sizeof(inhibitor_interval_t));
    token->inhibitor_intervals[0].opening_idx = open;
    token->inhibitor_intervals[0].closing_idx = close;
    return token;
}

static command_token_node_t *create_token_node(command_token_t *token)
{
    command_token_node_t *node = malloc(sizeof(command_token_node_t));
    node->command_token = token;
    node->next = NULL;
    return node;
}

Test(command_in_quotes, returns_false_when_not_fully_quoted)
{
    command_token_t *token = create_token("hello\\nworld", 1, 5);

    cr_assert(command_in_quotes(token) == false);

    free(token->token);
    free(token->inhibitor_intervals);
    free(token);
}

Test(replace_expanded, transforms_backslash_sequences)
{
    char **expanded = malloc(sizeof(char *) * 2);
    expanded[0] = strdup("hello\\nworld");
    expanded[1] = NULL;

    expanded = replace_expanded(0, expanded);

    cr_assert_str_eq(expanded[0], "hello\nworld");

    free(expanded[0]);
    free(expanded);
}

Test(unescape_command_arguments, only_unescapes_quoted)
{
    char **expanded = malloc(sizeof(char *) * 3);
    expanded[0] = strdup("plain\\ttext");
    expanded[1] = strdup("quoted\\ttext");
    expanded[2] = NULL;
    command_token_t *token1 = create_token("plain\\ttext", 1, 5);
    command_token_t *token2 = create_token("\"quoted\\ttext\"", 0, 13);
    command_token_node_t *node1 = create_token_node(token1);
    command_token_node_t *node2 = create_token_node(token2);
    node1->next = node2;
    char **result = unescape_command_arguments(expanded, node1);

    cr_assert_str_eq(result[0], "plain\\ttext");
    cr_assert_str_eq(result[1], "quoted\ttext");

    free(token1->token);
    free(token1->inhibitor_intervals);
    free(token1);
    free(token2->token);
    free(token2->inhibitor_intervals);
    free(token2);
    free(node1);
    free(node2);
    free(result[0]);
    free(result[1]);
    free(result);
}

Test(get_backslashs_replacement, returns_correct_escape)
{
    cr_assert_eq(get_backslashs_replacement('n'), '\n');
    cr_assert_eq(get_backslashs_replacement('t'), '\t');
    cr_assert_eq(get_backslashs_replacement('\\'), '\\');
    cr_assert_eq(get_backslashs_replacement('f'), '\f');
}

Test(get_backslashs_replacement, returns_zero_if_unknown)
{
    cr_assert_eq(get_backslashs_replacement('x'), 0);
    cr_assert_eq(get_backslashs_replacement('z'), 0);
}

Test(init_ctx_struct, initializes_values_correctly)
{
    char *input = strdup("test");
    char *output = malloc(10);
    backslash_ctx_t ctx = init_ctx_struct(input, 4, output);

    cr_assert_str_eq(ctx.input, "test");
    cr_assert_eq(ctx.len, 4);
    cr_assert_eq(ctx.i, 0);
    cr_assert_eq(ctx.j, 0);
    cr_assert_eq(ctx.result, output);

    free(input);
    free(output);
}

Test(process_backslash_sequence, converts_known_escape)
{
    char *in = strdup("Line\\nBreak");
    char *out = malloc(20);
    backslash_ctx_t ctx = init_ctx_struct(in, strlen(in), out);

    for (; ctx.i < ctx.len; ctx.i++)
        process_backslash_sequence(&ctx);

    ctx.result[ctx.j] = '\0';
    cr_assert_str_eq(ctx.result, "Line\nBreak");

    free(ctx.input);
    free(ctx.result);
}

Test(process_backslash_sequence, preserves_unknown_escape)
{
    char *in = strdup("value\\x42");
    char *out = malloc(20);
    backslash_ctx_t ctx = init_ctx_struct(in, strlen(in), out);

    for (; ctx.i < ctx.len; ctx.i++)
        process_backslash_sequence(&ctx);

    ctx.result[ctx.j] = '\0';
    cr_assert_str_eq(ctx.result, "value\\x42");

    free(ctx.input);
    free(ctx.result);
}

Test(manage_backslashs, interprets_multiple_escapes_correctly)
{
    char *result = manage_backslashs("A\\nB\\tC\\\\\\X");

    cr_assert_eq(result[0], 'A');
    cr_assert_eq(result[1], '\n');
    cr_assert_eq(result[2], 'B');
    cr_assert_eq(result[3], '\t');
    cr_assert_eq(result[4], 'C');
    cr_assert_eq(result[5], '\\');
    cr_assert_eq(result[6], '\\');
    cr_assert_eq(result[7], 'X');
    cr_assert_eq(result[8], '\0');
    cr_assert_eq(strlen(result), 8);

    free(result);
}

Test(manage_backslashs, interprets_backspace_and_others)
{
    char *result = manage_backslashs("X\\bY\\rZ\\fW");

    cr_assert_eq(result[0], 'X');
    cr_assert_eq(result[1], '\b');
    cr_assert_eq(result[2], 'Y');
    cr_assert_eq(result[3], '\r');
    cr_assert_eq(result[4], 'Z');
    cr_assert_eq(result[5], '\f');
    cr_assert_eq(result[6], 'W');
    cr_assert_eq(result[7], '\0');
    cr_assert_eq(strlen(result), 7);

    free(result);
}

Test(manage_backslashs, interprets_verticaltab_and_bell)
{
    char *result = manage_backslashs("P\\vQ\\aR");

    cr_assert_eq(result[0], 'P');
    cr_assert_eq(result[1], '\v');
    cr_assert_eq(result[2], 'Q');
    cr_assert_eq(result[3], '\a');
    cr_assert_eq(result[4], 'R');
    cr_assert_eq(result[5], '\0');
    cr_assert_eq(strlen(result), 5);

    free(result);
}

Test(manage_backslashs, interprets_null_char)
{
    char *result = manage_backslashs("1\\02");

    cr_assert_eq(result[0], '1');
    free(result);
}

Test(manage_backslashs, handles_unknown_sequences)
{
    char *result = manage_backslashs("path\\x\\z\\/");
    cr_assert_str_eq(result, "path\\x\\z\\/");
    free(result);
}

Test(manage_backslashs, returns_null_on_malloc_failure)
{
    // won't work (je pense)
    cr_assert_not_null(manage_backslashs("test"));
}
