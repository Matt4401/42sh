/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** execute
*/

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "env.h"
#include "execution_tree.h"
#include "my.h"
#include "sigint_handling.h"


static void handle_sigint([[maybe_unused]] int sig)
{
    kill(child_pid, SIGINT);
    interrupted = true;
    mini_printf("\n");
}

int execute(const char *executable_path, char **args, const environment_t
    *envp)
{
    char **envp_array;
    int status;

    if (executable_path == NULL || args == NULL || envp == NULL)
        return EXIT_FAILURE;
    interrupted = false;
    envp_array = get_env_as_array(envp);
    child_pid = fork();
    if (child_pid == -1)
        return -1;
    signal(SIGINT, handle_sigint);
    if (child_pid == 0) {
        execve(executable_path, args, envp_array);
        print_execve_error(executable_path);
        exit(EXIT_FAILURE);
    }
    waitpid(child_pid, &status, 0);
    handle_child_signal(status);
    free_double_ptr((void **) envp_array);
    return get_exit_status(status);
}
