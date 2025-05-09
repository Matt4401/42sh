/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** tokenized_inhibitors
*/

#include "command_tokenizing.h"

#include <stdio.h>
#include <string.h>

const inhibitor_t inhibitors[] = {
    {SINGLE_QUOTE, "'", "'", SINGLE_QUOTE_LEN},
    {DOUBLE_QUOTE, "\"", "\"", DOUBLE_QUOTE_LEN},
};

static int add_inhibitor_content(const inhibitor_t *inhibitor_ref,
    const char *command, char **final_token)
{
    int inhibitor_content_len = 0;

    for (int i = 0; command[i] != '\0' &&
        strncmp(command + i, inhibitor_ref->closing_str,
        inhibitor_ref->len) != 0; i++) {
        inhibitor_content_len++;
    }
    if (command[inhibitor_content_len] == '\0') {
        fprintf(stderr, "Unmatched '%s'.\n", inhibitor_ref->opening_str);
        return -1;
    }
    concatenate_with_final_token(final_token, command, inhibitor_content_len);
    return inhibitor_content_len;
}

int handle_inhibitors(command_token_t *next_token, const char *command,
    int *idx, int *token_len)
{
    const inhibitor_t *inhibitor_ref =
        find_opening_inhibitor_reference(command + *idx);
    int inhibitor_content_len;

    if (command[*idx] == '\\' &&
        find_opening_inhibitor_reference(command + *idx + 1) != NULL)
        *idx += 1;
    if (inhibitor_ref == NULL)
        return 1;
    inhibitor_content_len = add_inhibitor_content(inhibitor_ref, command +
        *idx + inhibitor_ref->len, &next_token->token);
    if (inhibitor_content_len == -1) {
        free_command_token(next_token);
        return -1;
    }
    add_inhibitor_interval(next_token, inhibitor_ref->type,
        *token_len, *token_len + inhibitor_content_len - 1);
    *idx += inhibitor_content_len + inhibitor_ref->len * 2;
    *token_len += inhibitor_content_len;
    return 0;
}
