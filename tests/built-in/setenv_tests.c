/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for set_env_var function
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdlib.h>
#include <string.h>

#include "env.h"
#include "shell_context.h"
#include "builtin_commands.h"

static void redirect_all_output(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

static shell_context_t *create_test_context(void)
{
    shell_context_t *context = malloc(sizeof(shell_context_t));
    environment_t *env = malloc(sizeof(environment_t));
    env_var_t **variables = malloc(sizeof(env_var_t *));
    env_var_t *home_var = malloc(sizeof(env_var_t));
    
    home_var->var = strdup("HOME");
    home_var->value = strdup("/home/user");
    home_var->next = NULL;
    
    *variables = home_var;
    env->variables = variables;
    env->local_variables = NULL;
    
    context->env = env;
    context->history = malloc(sizeof(history_t));
    
    return context;
}

static void free_test_context(shell_context_t *context)
{
    env_var_t *current = *context->env->variables;
    env_var_t *next;
    
    while (current != NULL) {
        next = current->next;
        free(current->var);
        free(current->value);
        free(current);
        current = next;
    }
    
    free(context->env->variables);
    free(context->env);
    free(context->history);
    free(context);
}

Test(set_env_var, set_new_variable)
{
    shell_context_t *context = create_test_context();
    char *command[] = {"setenv", "TESTVAR", "testvalue", NULL};
    int result;
    
    result = set_env_var(command, 3, context);
    
    cr_assert_eq(result, 0, "Expected return value 0, got %d", result);
    
    env_var_t *var = get_env_var(context->env, "TESTVAR");
    cr_assert_not_null(var, "Expected TESTVAR to be set");
    cr_assert_str_eq(var->value, "testvalue", "Expected TESTVAR value to be 'testvalue', got '%s'", var->value);
    
    free_test_context(context);
}

Test(set_env_var, update_existing_variable)
{
    shell_context_t *context = create_test_context();
    char *command[] = {"setenv", "HOME", "newvalue", NULL};
    int result;
    
    result = set_env_var(command, 3, context);
    
    cr_assert_eq(result, 0, "Expected return value 0, got %d", result);
    
    env_var_t *var = get_env_var(context->env, "HOME");
    cr_assert_not_null(var, "Expected HOME to exist");
    cr_assert_str_eq(var->value, "newvalue", "Expected HOME value to be 'newvalue', got '%s'", var->value);
    
    free_test_context(context);
}

Test(set_env_var, set_empty_value)
{
    shell_context_t *context = create_test_context();
    char *command[] = {"setenv", "EMPTYVAR", NULL};
    int result;
    
    result = set_env_var(command, 2, context);
    
    cr_assert_eq(result, 0, "Expected return value 0, got %d", result);
    
    env_var_t *var = get_env_var(context->env, "EMPTYVAR");
    cr_assert_not_null(var, "Expected EMPTYVAR to be set");
    cr_assert_str_eq(var->value, "", "Expected EMPTYVAR value to be empty, got '%s'", var->value);
    
    free_test_context(context);
}

Test(set_env_var, display_env_when_no_args, .init = redirect_all_output)
{
    shell_context_t *context = create_test_context();
    char *command[] = {"setenv", NULL};
    int result;
    
    result = set_env_var(command, 1, context);
    
    cr_assert_eq(result, 0, "Expected return value 0, got %d", result);
    
    free_test_context(context);
}