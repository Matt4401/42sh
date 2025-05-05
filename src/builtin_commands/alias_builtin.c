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

static void handle_alias_assignment(alias_t **alias_list, char *command)
{
    char *eq = strchr(command, '=');

    if (eq) {
        *eq = '\0';
        add_alias(alias_list, command, eq + 1);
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
        if (strchr(command[i], '='))
            handle_alias_assignment(&alias_list, command[i]);
        else
            handle_alias_lookup(alias_list, command[i]);
    }
    return 0;
}
