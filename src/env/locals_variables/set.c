/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** set
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "env.h"
#include "history.h"
#include "execution_tree.h"

void update_variable(local_variable_t *var, const char *new_value,
    environment_t *env)
{
    if (var->value)
        free(var->value);
    var->value = new_value ? strdup(new_value) : NULL;
    if (strcmp(var->name, LOCAL_PATH_VAR) == 0) {
        update_env_path(var, env);
    }
}

local_variable_t *find_variable(local_variable_t *head,
    const char *name)
{
    while (head) {
        if (strcmp(head->name, name) == 0)
            return head;
        head = head->next;
    }
    return NULL;
}

void insert_var_sorted(local_variable_t **head,
    local_variable_t *new_var)
{
    local_variable_t *current = NULL;

    if (!*head || strcmp(new_var->name, (*head)->name) < 0) {
        new_var->next = *head;
        *head = new_var;
        return;
    }
    current = *head;
    while (current->next && strcmp(new_var->name, current->next->name) > 0)
        current = current->next;
    new_var->next = current->next;
    current->next = new_var;
}

void add_or_update_var(environment_t *envp, const char *arg)
{
    char *name = extract_name(arg);
    char *value = extract_value(arg);
    local_variable_t *var = NULL;
    local_variable_t *new_var = NULL;

    if (!name) {
        free(value);
        return;
    }
    var = find_variable(envp->local_variables, name);
    if (var) {
        update_variable(var, value, envp);
    } else {
        new_var = create_var(name, value);
        if (new_var)
            insert_var_sorted(&envp->local_variables, new_var);
    }
    free(name);
    free(value);
}

static void print_all_local_vars(local_variable_t *head)
{
    while (head) {
        if (head->value)
            printf("%s\t%s\n", head->name, head->value);
        else
            printf("%s\n", head->name);
        head = head->next;
    }
}

int set_function(char **command, int nb_args, shell_context_t *shell_context)
{
    int to_skip = 0;
    int i = 1;

    if (!shell_context)
        return EXIT_FAILURE;
    if (nb_args == 1) {
        print_all_local_vars(shell_context->env->local_variables);
        return 0;
    }
    while (i < nb_args) {
        to_skip = handle_multiple_set(command, nb_args, shell_context, i);
        if (to_skip == EXIT_FAILURE)
            return EXIT_FAILURE;
        i += (to_skip == 0) ? 1 : to_skip;
    }
    return 0;
}
