/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** alias_builtin
*/

#include <stdio.h>
#include <string.h>
#include "alias.h"
#include "builtin_commands.h"

#include <stdlib.h>

static void concatenate_value_parts(char *value,
    char **value_parts, int value_count)
{
    for (int i = 0; i < value_count; i++) {
        strcat(value, value_parts[i]);
        if (i < value_count - 1)
            strcat(value, " ");
    }
}

static void handle_alias_assignment(alias_t **alias_list,
    char *name, char **value_parts, int value_count)
{
    size_t total_length = 0;
    char *value = NULL;

    if (name && value_parts && value_count > 0) {
        for (int i = 0; i < value_count; i++)
            total_length += strlen(value_parts[i]) + 1;
        value = malloc(total_length);
        if (!value)
            return;
        value[0] = '\0';
        concatenate_value_parts(value, value_parts, value_count);
        add_alias(alias_list, name, value);
        free(value);
    }
}

static void handle_alias_lookup(alias_t *alias_list, const char *command)
{
    const char *value = get_alias_value(alias_list, command);

    if (value)
        printf("%s\n", value);
}

int alias_builtin(char **command, int nb_args,
    [[maybe_unused]] environment_t *envp, [[maybe_unused]] history_t *history)
{
    static alias_t *alias_list = NULL;

    if (nb_args == 1) {
        list_aliases(alias_list);
        return 0;
    }
    for (int i = 1; i < nb_args; i++) {
        if (i + 1 < nb_args) {
            handle_alias_assignment(&alias_list, command[i],
                &command[i + 1], nb_args - i - 1);
            break;
        } else {
            handle_alias_lookup(alias_list, command[i]);
        }
    }
    return 0;
}
