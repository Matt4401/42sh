/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** tokenized_backticks
*/

#include "command_tokenizing.h"

#include "stdio.h"

int handle_backticks(command_token_t *next_token,
    const char *command, int *idx, int *token_len)
{
    int i = *idx + 1;
    int block_len = 0;

    while (command[i] != '\0' && command[i] != BACKTICKS_CHAR)
        i++;
    if (command[i] != BACKTICKS_CHAR) {
        fprintf(stderr, "Unmatched '%c'.\n", BACKTICKS_CHAR);
        return -1;
    }
    block_len = i - *idx + 1;
    if (!concatenate_with_final_token(&next_token->token, command + *idx,
        block_len))
        return -1;
    *idx += block_len;
    *token_len += block_len;
    return 0;
}
