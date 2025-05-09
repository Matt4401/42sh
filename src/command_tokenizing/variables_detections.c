/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** variables_detections
*/

#include "command_tokenizing.h"
#include "execution_tree.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>

static char *extract_variable_name(const char *token, const char **suffix)
{
    const char *end = NULL;
    size_t len = 0;

    if (token[1] != OPENING_BRACES) {
        *suffix = NULL;
        return strdup(token + 1);
    }
    end = strchr(token + 2, CLOSING_BRACES);
    if (!end) {
        fprintf(stderr, "Missing %c.\n", CLOSING_BRACES);
        return NULL;
    }
    len = end - (token + 2);
    *suffix = end + 1;
    return strndup(token + 2, len);
}

static char *handle_local_path_variable(local_variable_t *local_var)
{
    if (!local_var->value)
        return NULL;
    return convert_path_format(strdup(local_var->value));
}

static char *handle_regular_variable(local_variable_t *local_var)
{
    if (!local_var->value)
        return NULL;
    return strdup(local_var->value);
}

static char *find_local_variable(const char *var_name, environment_t *env)
{
    local_variable_t *local_var = env->local_variables;

    while (local_var != NULL) {
        if (strcmp(local_var->name, var_name) != 0) {
            local_var = local_var->next;
            continue;
        }
        if (strcmp(var_name, LOCAL_PATH_VAR) == 0)
            return handle_local_path_variable(local_var);
        return handle_regular_variable(local_var);
    }
    return NULL;
}

static char *find_env_variable(const char *var_name, environment_t *env)
{
    env_var_t *env_var = *env->variables;

    while (env_var != NULL) {
        if (strcmp(env_var->var, var_name) == 0)
            return strdup(env_var->value);
        env_var = env_var->next;
    }
    return NULL;
}

static char *append_suffix(char *var_value, const char *suffix)
{
    char *result = NULL;
    size_t total_len = 0;

    if (suffix && *suffix != '\0') {
        total_len = strlen(var_value) + strlen(suffix) + 1;
        result = malloc(total_len);
        if (!result) {
            free(var_value);
            return NULL;
        }
        strcpy(result, var_value);
        strcat(result, suffix);
        free(var_value);
        return result;
    }
    return var_value;
}

static char *expand_variable(const char *token, environment_t *env,
    char *result)
{
    const char *suffix = NULL;
    char *var_name = NULL;
    char *var_value = NULL;

    if (token == NULL || token[0] != DOLLAR_SIGN)
        return strdup(token);
    var_name = extract_variable_name(token, &suffix);
    if (!var_name)
        return NULL;
    var_value = find_local_variable(var_name, env);
    if (!var_value)
        var_value = find_env_variable(var_name, env);
    if (!var_value) {
        fprintf(stderr, "%s: Undefined variable.\n", var_name);
        free(var_name);
        return NULL;
    }
    result = append_suffix(var_value, suffix);
    free(var_name);
    return result;
}

command_token_t *expand_token_with_vars(environment_t *env,
    command_token_t *next_token, int *idx)
{
    char *expanded_token = NULL;
    char *result = NULL;
    size_t original_length = 0;

    if (next_token == NULL || next_token->token == NULL)
        return next_token;
    expanded_token = expand_variable(next_token->token, env, result);
    if (!expanded_token)
        return NULL;
    original_length = strlen(next_token->token);
    free(next_token->token);
    next_token->token = expanded_token;
    *idx += strlen(expanded_token) - original_length;
    return next_token;
}
