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
        if (command[i] == CLOSING_PARENTHESIS)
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

static bool copy_parenthesis_block(tokenized_parenthesis_t *tp_struct,
    int start, int end)
{
    int block_len = end - start + 1;

    if (tp_struct->command[end + 1] == CLOSING_PARENTHESIS) {
        fprintf(stderr, "Too many '%c's.\n", CLOSING_PARENTHESIS);
        return false;
    }
    if (!concatenate_with_final_token(&tp_struct->token->token,
        tp_struct->command + start, block_len))
        return false;
    tp_struct->token_len += block_len;
    return true;
}

int handle_parentheses(command_token_t *next_token,
    const char *command, int *idx, int *token_len)
{
    tokenized_parenthesis_t tp_struct = {
        .command = command,
        .idx = *idx,
        .token_len = *token_len,
        .token = next_token
    };
    int closing_idx = find_matching_parenthesis(command, tp_struct.idx);

    if (closing_idx == -1)
        return -1;
    if (!copy_parenthesis_block(&tp_struct, tp_struct.idx, closing_idx))
        return -1;
    *idx = closing_idx + 1;
    // printf("index en sortant: %d\n", *idx);
    *token_len = tp_struct.token_len;
    // printf("token en sortant de handle parenthesis: %s\n", next_token->token);
    return 0;
}
