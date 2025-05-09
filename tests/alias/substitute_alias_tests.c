/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** substitute_alias_tests
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <string.h>
#include <stdlib.h>

#include "shell_context.h"
#include "shell_loop.h"
#include "alias.h"

static alias_t *create_test_alias_list(void)
{
    alias_t *alias1 = malloc(sizeof(alias_t));
    alias_t *alias2 = malloc(sizeof(alias_t));
    alias_t *alias3 = malloc(sizeof(alias_t));

    alias1->name = strdup("ls");
    alias1->value = strdup("ls -l");
    alias1->next = alias2;

    alias2->name = strdup("grepword");
    alias2->value = strdup("grep -n");
    alias2->next = alias3;

    alias3->name = strdup("ll");
    alias3->value = strdup("ls -la");
    alias3->next = NULL;

    return alias1;
}

static void free_test_alias_list(alias_t *alias_list)
{
    alias_t *current = alias_list;
    alias_t *next;

    while (current != NULL) {
        next = current->next;
        free(current->name);
        free(current->value);
        free(current);
        current = next;
    }
}

Test(substitute_aliases, basic_substitution)
{
    char input[MAX_INPUT_LENGTH] = "ls";
    shell_context_t context;
    
    context.alias_list = create_test_alias_list();
    substitute_aliases(input, &context);
    
    cr_assert_str_eq(input, "ls -l ");
    
    free_test_alias_list(context.alias_list);
}

Test(substitute_aliases, multiple_aliases)
{
    char input[MAX_INPUT_LENGTH] = "ls file | grepword pattern";
    shell_context_t context;
    
    context.alias_list = create_test_alias_list();
    substitute_aliases(input, &context);
    
    cr_assert_str_eq(input, "ls -l file | grep -n pattern ");
    
    free_test_alias_list(context.alias_list);
}

Test(substitute_aliases, no_aliases)
{
    char input[MAX_INPUT_LENGTH] = "cat file.txt";
    shell_context_t context;
    
    context.alias_list = create_test_alias_list();
    substitute_aliases(input, &context);
    
    cr_assert_str_eq(input, "cat file.txt ");
    
    free_test_alias_list(context.alias_list);
}

Test(substitute_aliases, empty_alias_list)
{
    char input[MAX_INPUT_LENGTH] = "ls file.txt";
    shell_context_t context;
    
    context.alias_list = NULL;
    substitute_aliases(input, &context);
    
    cr_assert_str_eq(input, "ls file.txt ");
}

Test(substitute_aliases, empty_input)
{
    char input[MAX_INPUT_LENGTH] = "";
    shell_context_t context;
    
    context.alias_list = create_test_alias_list();
    substitute_aliases(input, &context);
    
    cr_assert_str_eq(input, "");
    
    free_test_alias_list(context.alias_list);
}

Test(substitute_aliases, aliases_different_positions)
{
    char input[MAX_INPUT_LENGTH] = "echo before ls between grepword after";
    shell_context_t context;
    
    context.alias_list = create_test_alias_list();
    substitute_aliases(input, &context);
    
    cr_assert_str_eq(input, "echo before ls -l between grep -n after ");
    
    free_test_alias_list(context.alias_list);
}

Test(substitute_aliases, complex_command)
{
    char input[MAX_INPUT_LENGTH] = "ll /etc | grepword config > output.txt";
    shell_context_t context;
    
    context.alias_list = create_test_alias_list();
    substitute_aliases(input, &context);
    
    cr_assert_str_eq(input, "ls -la /etc | grep -n config > output.txt ");
    
    free_test_alias_list(context.alias_list);
}