/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** get formatted command
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <criterion/internal/ordered-set.h>

#include "command_tokenizing.h"
#include "operators.h"
#include "special_expressions.h"

const special_expr_t special_expressions[] = {
    {"~", HOME_OG_EXPRESSION_LEN, get_home_directory, HOME_ENV_ERR},
    {"$?", LAST_EXIT_OG_EXPRESSION_LEN, get_last_exit_status, LAST_EXIT_ERR},
    {"!!", LAST_CMD_OG_EXPRESSION_LEN, get_last_command, LAST_CMD_ERR}
};

static bool is_operator_at_index(const char *str)
{
    const operator_t *op = find_operator_reference(str);

    return op != NULL;
}

static char *get_previous_token(command_token_node_t *tokenized_command)
{
    command_token_node_t *last = NULL;

    if (!tokenized_command)
        return NULL;
    last = tokenized_command;
    while (last->next)
        last = last->next;
    if (last->command_token && last->command_token->token)
        return last->command_token->token;
    return NULL;
}

static bool is_invalid_parentheses_sequence(invalid_parenthesis_t *ip)
{
    size_t len_prev = 0;
    int tmp_idx = 0;

    if (!ip->previous_token || !ip->token || !ip->token->token)
        return false;
    len_prev = strlen(ip->previous_token);
    if (len_prev == 0 || ip->previous_token[len_prev - 1]
        != CLOSING_PARENTHESIS)
        return false;
    tmp_idx = ip->last_token_end + 1;
    while (is_space(ip->command[tmp_idx]))
        tmp_idx++;
    if (ip->command[tmp_idx] && !is_operator_at_index(ip->command + tmp_idx)) {
        fprintf(stderr, "Badly placed ()'s.\n");
        return true;
    }
    return false;
}

static bool skip_spaces_and_check_end(const char *command, int *idx)
{
    while (is_space(command[*idx]))
        (*idx)++;
    return command[*idx] == '\0';
}

static bool add_next_token(invalid_parenthesis_t *ip, environment_t *env)
{
    if (skip_spaces_and_check_end(ip->command, ip->idx))
        return true;
    ip->previous_token = get_previous_token(*ip->tokenized_command);
    ip->token = get_next_token(ip->command, ip->idx, env);
    if (!ip->token) {
        free_tokenized_command(ip->tokenized_command);
        return false;
    }
    ip->current_idx = *(ip->idx);
    if (is_invalid_parentheses_sequence(ip)) {
        free_command_token(ip->token);
        free_tokenized_command(ip->tokenized_command);
        return false;
    }
    ip->last_token_end = *(ip->idx) - 1;
    add_token_node(ip->tokenized_command, ip->token);
    return true;
}

command_token_node_t **get_tokenized_command(const char *command,
    const shell_context_t *shell_context)
{
    command_token_node_t **tokenized_command =
        malloc(sizeof(command_token_node_t *));
    invalid_parenthesis_t ip;
    int idx = 0;

    if (!tokenized_command)
        return NULL;
    *tokenized_command = NULL;
    ip.tokenized_command = tokenized_command;
    ip.command = command;
    ip.idx = &idx;
    ip.last_token_end = -1;
    while (command[idx] != '\0') {
        if (!add_next_token(&ip, shell_context->env))
            return NULL;
        ip.last_token_end = idx - 1;
    }
    return tokenized_command;
}
