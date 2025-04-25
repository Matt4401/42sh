/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** get command len
*/

#include "command_tokenizing.h"

int get_command_len(command_token_t **command)
{
    int len = 0;

    while (command[len] != NULL) {
        len++;
    }
    return len;
}
