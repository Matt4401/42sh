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
#include "execution_tree.h"
#include "background.h"

int handle_background(const exec_tree_t *left_child,
    const exec_tree_t *right_child, const shell_context_t *shell_context)
{
    pid_t pid;

    if (!left_child || !shell_context)
        return -1;
    pid = fork();
    if (pid < 0) {
        perror("fork");
        return -1;
    }
    if (pid == 0) {
        execute_tree(left_child, shell_context);
        exit(EXIT_SUCCESS);
    }
    add_background_task(pid, left_child->command[0]->command_token->token);
    if (right_child)
        execute_tree(right_child, shell_context);
    return 0;
}
