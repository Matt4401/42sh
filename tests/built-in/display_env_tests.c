/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for display_env function
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdlib.h>
#include <string.h>

#include "env.h"
#include "shell_context.h"
#include "builtin_commands.h"

static void redirect_all_stdout(void)
{
    cr_redirect_stdout();
}

static shell_context_t *create_test_context(void)
{
    shell_context_t *context = malloc(sizeof(shell_context_t));
    environment_t *env = malloc(sizeof(environment_t));
    env_var_t **variables = malloc(sizeof(env_var_t *));
    env_var_t *var1 = malloc(sizeof(env_var_t));
    env_var_t *var2 = malloc(sizeof(env_var_t));
    
    var1->var = strdup("HOME");
    var1->value = strdup("/home/user");
    var1->next = var2;
    
    var2->var = strdup("PATH");
    var2->value = strdup("/usr/bin:/bin");
    var2->next = NULL;
    
    *variables = var1;
    env->variables = variables;
    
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

Test(display_env, normal_behavior, .init = redirect_all_stdout)
{
    shell_context_t *context = create_test_context();
    char *command[] = {"env", NULL};
    int result;
    
    result = display_env(command, 1, context);
    
    cr_assert_eq(result, 0, "Expected return value 0, got %d", result);
    
    free_test_context(context);
}

Test(display_env, null_command)
{
    shell_context_t *context = create_test_context();
    int result;
    
    result = display_env(NULL, 1, context);
    
    cr_assert_eq(result, EXIT_FAILURE, "Expected EXIT_FAILURE with NULL command");
    
    free_test_context(context);
}

Test(display_env, zero_args)
{
    shell_context_t *context = create_test_context();
    char *command[] = {"env", NULL};
    int result;
    
    result = display_env(command, 0, context);
    
    cr_assert_eq(result, EXIT_FAILURE, "Expected EXIT_FAILURE with 0 args");
    
    free_test_context(context);
}

Test(display_env, null_env)
{
    shell_context_t *context = create_test_context();
    char *command[] = {"env", NULL};
    int result;
    
    free(context->env->variables);
    free(context->env);
    context->env = NULL;
    
    result = display_env(command, 1, context);
    
    cr_assert_eq(result, EXIT_FAILURE, "Expected EXIT_FAILURE with NULL env");
    
    free(context->history);
    free(context);
}

Test(display_env, null_history)
{
    shell_context_t *context = create_test_context();
    char *command[] = {"env", NULL};
    int result;
    
    free(context->history);
    context->history = NULL;
    
    result = display_env(command, 1, context);
    
    cr_assert_eq(result, EXIT_FAILURE, "Expected EXIT_FAILURE with NULL history");
    
    free_test_context(context);
}

Test(display_env, empty_env, .init = redirect_all_stdout)
{
    shell_context_t *context = create_test_context();
    char *command[] = {"env", NULL};
    int result;
    
    env_var_t *current = *context->env->variables;
    env_var_t *next;
    
    while (current != NULL) {
        next = current->next;
        free(current->var);
        free(current->value);
        free(current);
        current = next;
    }
    
    *context->env->variables = NULL;
    
    result = display_env(command, 1, context);
    
    cr_assert_eq(result, 0, "Expected return value 0, got %d", result);
    cr_assert_stdout_eq_str("");
    
    free(context->env->variables);
    free(context->env);
    free(context->history);
    free(context);
}