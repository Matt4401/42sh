/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** get command info
*/

#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "builtin_commands.h"
#include "execution_tree.h"
#include "my.h"

const builtin_command_t builtin_commands[] = {
    {"cd", &my_cd},
    {"env", &display_env},
    {"setenv", &set_env_var},
    {"unsetenv", &unset_env_var},
    {"history", &print_history},
    {"set", &set_function},
    {"unset", &unset_function},
    {"alias", &alias_builtin},
    {"unalias", &unalias_builtin},
    {"where", &where_builtin},
    {"which", &which_builtin},
    {"jobs", &jobs_builtin},
    {"fg", &fg_builtin},
    {"kill", &kill_builtin},
    {"exit", &exit_builtin}
};

command_info_t *get_command_info(const char *command_name,
    const environment_t *env)
{
    command_info_t *infos = malloc(sizeof(command_info_t));
    const builtin_command_t *builtin_reference;

    if (infos == NULL)
        return NULL;
    builtin_reference = get_builtin_reference(command_name);
    if (builtin_reference == NULL) {
        infos->command_type = EXTERNAL;
        infos->binary_path = is_path(command_name) ?
            strdup(command_name) : get_binary(command_name, env);
        if (infos->binary_path == NULL ||
            access(infos->binary_path, F_OK) != 0) {
            my_perror(command_name, "Command not found", true);
            return NULL;
        }
    } else {
        infos->binary_path = NULL;
        infos->command_type = BUILTIN;
    }
    return infos;
}
