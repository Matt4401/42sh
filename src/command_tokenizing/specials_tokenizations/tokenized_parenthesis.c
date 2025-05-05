/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** tokenized_parenthesis
*/

#include "command_tokenizing.h"

#include <stdio.h>

static int find_matching_parenthesis(const char *command, int start_idx)
{
    int depth = 1;

    for (int i = start_idx + 1; command[i] != '\0'; i++) {
        if (command[i] == OPENING_PARENTHESIS)
            depth++;
        else if (command[i] == CLOSING_PARENTHESIS)
            depth--;
        if (depth == 0)
            return i;
        if (depth < 0) {
            fprintf(stderr, "Too many '%c's.\n", CLOSING_PARENTHESIS);
            return -1;
        }
    }
    if (depth > 0)
        fprintf(stderr, "Unmatched '%c'\n", OPENING_PARENTHESIS);
    return -1;
}

static bool copy_parenthesis_block(command_token_t *token,
    const char *command, int start, int end, int *token_len)
{
    int block_len = end - start + 1;

    if (command[end + 1] == CLOSING_PARENTHESIS) {
        fprintf(stderr, "Too many '%c's.\n", CLOSING_PARENTHESIS);
        return false;
    }
    if (!concatenate_with_final_token(&token->token, command + start,
        block_len))
        return false;
    *token_len += block_len;
    return true;
}

int handle_parentheses(command_token_t *next_token,
    const char *command, int *idx, int *token_len)
{
    int closing_idx = find_matching_parenthesis(command, *idx);

    if (closing_idx == -1)
        return -1;
    if (!copy_parenthesis_block(next_token, command, *idx,
        closing_idx, token_len))
        return -1;
    *idx = closing_idx + 1;
    return 0;
}
