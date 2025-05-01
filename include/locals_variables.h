/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** locals_variables
*/

#ifndef LOCALS_VARIABLES_H_
    #define LOCALS_VARIABLES_H_

    #define MAX_ID_LENGTH 10

    #include <stdbool.h>

typedef struct local_variable {
    char *name;
    char *value;
    struct local_variable *next;
} local_variable_t;

typedef struct user_info_s {
    char uid_buf[MAX_ID_LENGTH];
    char gid_buf[MAX_ID_LENGTH];
    const char *user;
    const char *group;
    const char *home;
    const char *path;
} user_info_t;

void free_locals_variables(local_variable_t *local_var);
void add_intern_var(local_variable_t **head,
    const char *name, const char *value);
local_variable_t *create_var(const char *name, const char *value);
local_variable_t *init_internal_variables(bool is_default_env);
char *extract_value(const char *arg);
char *extract_name(const char *arg);
void update_variable(local_variable_t *var, const char *new_value);
local_variable_t *find_variable(local_variable_t *head,
    const char *name);
void insert_var_sorted(local_variable_t **head,
    local_variable_t *new_var);

#endif /* !LOCALS_VARIABLES_H_ */
