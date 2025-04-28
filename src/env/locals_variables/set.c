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

static char *extract_name(const char *arg)
{
    char *equal = strchr(arg, '=');

    if (!equal)
        return strdup(arg);
    return strndup(arg, equal - arg);
}

static char *extract_value(const char *arg)
{
    char *equal = strchr(arg, '=');

    if (!equal)
        return NULL;
    return strdup(equal + 1);
}

static void update_variable(local_variable_t *var, const char *new_value)
{
    if (var->value)
        free(var->value);
    var->value = new_value ? strdup(new_value) : NULL;
}

static local_variable_t *find_variable(local_variable_t *head,
    const char *name)
{
    while (head) {
        if (strcmp(head->name, name) == 0)
            return head;
        head = head->next;
    }
    return NULL;
}

static void insert_var_sorted(local_variable_t **head,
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

static void add_or_update_var(environment_t *envp, const char *arg)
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
        update_variable(var, value);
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

int set_function(char **command, int nb_args, environment_t *envp,
    history_t *history)
{
    if (!envp)
        return EXIT_FAILURE;
    if (nb_args == 1) {
        print_all_local_vars(envp->local_variables);
    } else {
        for (int i = 1; i < nb_args; i++) {
            add_or_update_var(envp, command[i]);
        }
    }
    (void)history;
    return 0;
}
