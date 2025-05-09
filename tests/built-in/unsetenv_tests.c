/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for unset_env_var function
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdlib.h>
#include <string.h>

#include "env.h"
#include "shell_context.h"
#include "builtin_commands.h"

static void redirect_all_stderr(void)
{
    cr_redirect_stderr();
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

Test(unset_env_var, remove_existing_variable)
{
    shell_context_t *context = create_test_context();
    char *command[] = {"unsetenv", "HOME", NULL};
    int result;
    
    result = unset_env_var(command, 2, context);
    
    cr_assert_eq(result, 0, "Expected return value 0, got %d", result);
    
    env_var_t *var = get_env_var(context->env, "HOME");
    cr_assert_null(var, "Expected HOME to be removed, but it still exists");
    
    free_test_context(context);
}

Test(unset_env_var, remove_nonexistent_variable)
{
    shell_context_t *context = create_test_context();
    char *command[] = {"unsetenv", "NONEXISTENT", NULL};
    int result;
    
    result = unset_env_var(command, 2, context);
    
    cr_assert_eq(result, 0, "Expected return value 0, got %d", result);
    
    env_var_t *var = get_env_var(context->env, "NONEXISTENT");
    cr_assert_null(var, "Expected NONEXISTENT to not exist, but it was found");
    
    free_test_context(context);
}

Test(unset_env_var, too_few_arguments, .init = redirect_all_stderr)
{
    shell_context_t *context = create_test_context();
    char *command[] = {"unsetenv", NULL};
    int result;
    
    result = unset_env_var(command, 1, context);
    
    cr_assert_eq(result, EXIT_FAILURE, "Expected EXIT_FAILURE with too few arguments");
    cr_assert_stderr_eq_str("unsetenv: Too few arguments.\n");
    
    free_test_context(context);
}

Test(unset_env_var, null_command)
{
    shell_context_t *context = create_test_context();
    int result;
    
    result = unset_env_var(NULL, 1, context);
    
    cr_assert_eq(result, EXIT_FAILURE, "Expected EXIT_FAILURE with NULL command");
    
    free_test_context(context);
}

Test(unset_env_var, null_env)
{
    shell_context_t *context = create_test_context();
    char *command[] = {"unsetenv", "HOME", NULL};
    int result;
    
    free(context->env->variables);
    free(context->env);
    context->env = NULL;
    
    result = unset_env_var(command, 2, context);
    
    cr_assert_eq(result, EXIT_FAILURE, "Expected EXIT_FAILURE with NULL env");
    
    free(context->history);
    free(context);
}

Test(unset_env_var, null_history)
{
    shell_context_t *context = create_test_context();
    char *command[] = {"unsetenv", "HOME", NULL};
    int result;
    
    free(context->history);
    context->history = NULL;
    
    result = unset_env_var(command, 2, context);
    
    cr_assert_eq(result, EXIT_FAILURE, "Expected EXIT_FAILURE with NULL history");
    
    free_test_context(context);
}