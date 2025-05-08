/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** handle_background
*/
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include "execution_tree.h"

#include "background.h"

/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** handle_background
*/
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "execution_tree.h"
#include "background.h"
#include "command_tokenizing.h"

static size_t calculate_total_length(command_token_node_t **command_tokens)
{
    size_t total_length = 0;
    command_token_node_t *current = *command_tokens;

    while (current) {
        total_length += strlen(current->command_token->token) + 1;
        current = current->next;
    }
    return total_length;
}

static void concatenate_tokens(char *result,
    command_token_node_t **command_tokens)
{
    command_token_node_t *current = *command_tokens;

    result[0] = '\0';
    while (current) {
        strcat(result, current->command_token->token);
        if (current->next)
            strcat(result, " ");
        current = current->next;
    }
}

char *reconstruct_command(command_token_node_t **command_tokens)
{
    size_t total_length = 0;
    char *result = NULL;

    if (!command_tokens || !*command_tokens)
        return NULL;
    total_length = calculate_total_length(command_tokens);
    result = malloc(total_length);
    if (!result)
        return NULL;
    concatenate_tokens(result, command_tokens);
    return result;
}

static int fork_and_execute(const exec_tree_t *left_child,
    const shell_context_t *shell_context, char *full_command)
{
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        free(full_command);
        return -1;
    }
    if (pid == 0) {
        execute_tree(left_child, shell_context);
        free(full_command);
        exit(EXIT_SUCCESS);
    }
    add_background_task(shell_context->background_tasks, pid, full_command);
    return 0;
}

int handle_background(const exec_tree_t *left_child,
    const exec_tree_t *right_child, const shell_context_t *shell_context)
{
    char *full_command = NULL;

    if (!left_child || !shell_context)
        return -1;
    full_command = reconstruct_command(left_child->command);
    if (!full_command)
        return -1;
    if (fork_and_execute(left_child, shell_context, full_command) < 0)
        return -1;
    free(full_command);
    if (right_child)
        execute_tree(right_child, shell_context);
    return 0;
}
