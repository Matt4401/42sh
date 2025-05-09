/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for my_cd function
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>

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
    env_var_t *home_var = malloc(sizeof(env_var_t));
    
    home_var->var = strdup("HOME");
    home_var->value = strdup("/tmp");
    home_var->next = NULL;
    
    *variables = home_var;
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

// Setup and teardown to save and restore the current directory
static char original_dir[MAX_PATH_LENGTH];

static void save_current_dir(void)
{
    getcwd(original_dir, MAX_PATH_LENGTH);
}

static void restore_current_dir(void)
{
    chdir(original_dir);
}

Test(my_cd, change_to_tmp, .init = save_current_dir, .fini = restore_current_dir)
{
    shell_context_t *context = create_test_context();
    char *command[] = {"cd", "/tmp", NULL};
    char current_dir[MAX_PATH_LENGTH];
    int result;
    
    result = my_cd(command, 2, context);
    
    getcwd(current_dir, MAX_PATH_LENGTH);
    cr_assert_eq(result, EXIT_SUCCESS, "Expected return value EXIT_SUCCESS, got %d", result);
    cr_assert_str_eq(current_dir, "/tmp", "Expected current directory to be /tmp, got %s", current_dir);
    
    free_test_context(context);
}

Test(my_cd, change_to_home, .init = save_current_dir, .fini = restore_current_dir)
{
    shell_context_t *context = create_test_context();
    char *command[] = {"cd", NULL};
    char current_dir[MAX_PATH_LENGTH];
    int result;
    
    result = my_cd(command, 1, context);
    
    getcwd(current_dir, MAX_PATH_LENGTH);
    cr_assert_eq(result, EXIT_SUCCESS, "Expected return value EXIT_SUCCESS, got %d", result);
    cr_assert_str_eq(current_dir, "/tmp", "Expected current directory to be /tmp, got %s", current_dir);
    
    free_test_context(context);
}

Test(my_cd, previous_directory, .init = save_current_dir, .fini = restore_current_dir)
{
    shell_context_t *context = create_test_context();
    char *first_change[] = {"cd", "/tmp", NULL};
    char *second_change[] = {"cd", "/", NULL};
    char *back_command[] = {"cd", "-", NULL};
    char current_dir[MAX_PATH_LENGTH];
    int result;
    
    my_cd(first_change, 2, context);
    my_cd(second_change, 2, context);
    result = my_cd(back_command, 2, context);
    
    getcwd(current_dir, MAX_PATH_LENGTH);
    cr_assert_eq(result, EXIT_SUCCESS, "Expected return value EXIT_SUCCESS, got %d", result);
    cr_assert_str_eq(current_dir, "/tmp", "Expected directory to be /tmp, got %s", current_dir);
    
    free_test_context(context);
}

Test(my_cd, too_many_arguments, .init = redirect_all_stderr)
{
    shell_context_t *context = create_test_context();
    char *command[] = {"cd", "/tmp", "extra_arg", NULL};
    int result;
    
    result = my_cd(command, 3, context);
    
    cr_assert_eq(result, EXIT_FAILURE, "Expected EXIT_FAILURE with too many arguments");
    cr_assert_stderr_eq_str("cd: Too many arguments.\n");
    
    free_test_context(context);
}

Test(my_cd, non_existent_directory, .init = redirect_all_stderr)
{
    shell_context_t *context = create_test_context();
    char *command[] = {"cd", "/non_existent_directory", NULL};
    int result;
    
    result = my_cd(command, 2, context);
    
    cr_assert_eq(result, EXIT_FAILURE, "Expected EXIT_FAILURE with non-existent directory");
    
    free_test_context(context);
}

Test(my_cd, null_command)
{
    shell_context_t *context = create_test_context();
    int result;
    
    result = my_cd(NULL, 1, context);
    
    cr_assert_eq(result, EXIT_FAILURE, "Expected EXIT_FAILURE with NULL command");
    
    free_test_context(context);
}

Test(my_cd, null_env)
{
    shell_context_t *context = create_test_context();
    char *command[] = {"cd", "/tmp", NULL};
    int result;
    
    free(context->env->variables);
    free(context->env);
    context->env = NULL;
    
    result = my_cd(command, 2, context);
    
    cr_assert_eq(result, EXIT_FAILURE, "Expected EXIT_FAILURE with NULL env");
    
    free(context->history);
    free(context);
}

Test(my_cd, null_history)
{
    shell_context_t *context = create_test_context();
    char *command[] = {"cd", "/tmp", NULL};
    int result;
    
    free(context->history);
    context->history = NULL;
    
    result = my_cd(command, 2, context);
    
    cr_assert_eq(result, EXIT_FAILURE, "Expected EXIT_FAILURE with NULL history");
    
    free_test_context(context);
}

Test(my_cd, no_home_directory, .init = redirect_all_stderr)
{
    shell_context_t *context = create_test_context();
    char *command[] = {"cd", NULL};
    int result;
    env_var_t *current = *context->env->variables;

    free(current->var);
    free(current->value);
    free(current);
    *context->env->variables = NULL;
    
    result = my_cd(command, 1, context);
    
    cr_assert_eq(result, EXIT_FAILURE, "Expected EXIT_FAILURE with no home directory");
    cr_assert_stderr_eq_str("No home directory.\n");
    
    free(context->env->variables);
    free(context->env);
    free(context->history);
    free(context);
}