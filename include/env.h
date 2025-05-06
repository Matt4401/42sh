/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** my env header
*/

#ifndef MY_ENV_H
    #define MY_ENV_H

    #define HOME_ENV_VAR "HOME"
    #define MAX_HOST_NAME 255
    #define PATH_MAX 4096
    #define UNKNOWN_INFO "unknown"
    #define ROOT_PATH "/"
    #define NB_DEFAULT_ENV_VAR 12
    #define PARENTHESIS_SIZE 2

    #include <stdbool.h>
    #include "locals_variables.h"

typedef struct env_var {
    char *var;
    char *value;
    struct env_var *next;
} env_var_t;

typedef struct {
    int nb_var;
    env_var_t **variables;
    local_variable_t *local_variables;
} environment_t;

void update_variable(local_variable_t *var, const char *new_value,
    environment_t *env);
int add_env_var(environment_t *environment, const char *var,
    const char *value);
bool check_env_var_syntax(const char *var);
environment_t *create_env(void);
void delete_env_var(environment_t *environment, const char *var);
void free_env(environment_t *env);
void free_env_var(env_var_t *env_var);
char **get_env_as_array(const environment_t *env);
environment_t *get_env_as_ll(char **envp);
env_var_t *get_env_var(const environment_t *env, const char *name);
environment_t *build_default_env(environment_t *env);
void get_basic_info(char *hostname, char *cwd,
    const char **user, const char **group);
void add_or_update_var(environment_t *envp, const char *arg);
char *convert_path_format(char *input);
char *env_to_local_path_format(char *env_path);
char *local_to_env_path_format(char *local_path);
void update_env_path(local_variable_t *path_var, environment_t *env);

#endif //MY_ENV_H
