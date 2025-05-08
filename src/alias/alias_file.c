/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** alias_file
*/

/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** load_aliases
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "alias.h"
#include "shell_loop.h"

static void trim_quotes(char **value)
{
    size_t len = strlen(*value);

    if ((*value)[len - 1] == '\'' || (*value)[len - 1] == '"') {
        (*value)[len - 1] = '\0';
        (*value)++;
    }
}

static void extract_alias_name_value(char *line_copy,
    char **name, char **value)
{
    char *equal_sign = strchr(line_copy, '=');

    if (equal_sign) {
        *equal_sign = '\0';
        *name = line_copy + 6;
        *value = equal_sign + 1;
        if (**value == '\'' || **value == '"') {
            trim_quotes(value);
        }
    }
}

static void parse_alias_line(const char *line, alias_t **alias_list)
{
    char *name = NULL;
    char *value = NULL;
    char *line_copy = strdup(line);

    if (!line_copy)
        return;
    if (strncmp(line_copy, "alias ", 6) == 0) {
        extract_alias_name_value(line_copy, &name, &value);
        if (name && *name != '\0' && value && *value != '\0')
            add_alias(alias_list, name, value);
        else
            fprintf(stderr, "Error: Invalid alias definition: '%s'\n", line);
    }
    free(line_copy);
}

void load_aliases(alias_t **alias_list)
{
    char *home_dir = getenv("HOME");
    char alias_file_path[MAX_INPUT_LENGTH];
    FILE *file;
    char line[MAX_INPUT_LENGTH];

    if (!home_dir)
        return;
    snprintf(alias_file_path, sizeof(alias_file_path),
        "%s/%s", home_dir, ALIAS_FILE);
    file = fopen(alias_file_path, "r");
    if (!file)
        return;
    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\n")] = '\0';
        parse_alias_line(line, alias_list);
    }
    fclose(file);
}
