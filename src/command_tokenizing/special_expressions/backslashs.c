/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** backslashs
*/

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "special_expressions.h"

char *manage_backslashs(const char *input)
{
    size_t len = strlen(input);
    char *result = malloc(len + 1);
    if (!result) return NULL;

    size_t j = 0;
    for (size_t i = 0; i < len; i++) {
        if (input[i] == BS_BACKSLASH && i + 1 < len) {
            i++;
            switch (input[i]) {
                case 'n': result[j++] = BS_NEWLINE; break;
                case 't': result[j++] = BS_TAB; break;
                case 'r': result[j++] = BS_CARRIAGERETURN; break;
                case 'b': result[j++] = BS_BACKSPACE; break;
                case 'a': result[j++] = BS_BELL; break;
                case 'f': result[j++] = BS_FORMFEED; break;
                case 'v': result[j++] = BS_VERTICALTAB; break;
                case '\\': result[j++] = BS_BACKSLASH; break;
                case '"': result[j++] = BS_DOUBLEQUOTE; break;
                case '\'': result[j++] = BS_SINGLEQUOTE; break;
                case '0': result[j++] = BS_NULL; break;
                default:
                    result[j++] = BS_BACKSLASH;
                    result[j++] = input[i];
            }
        } else {
            result[j++] = input[i];
        }
    }
    result[j] = '\0';
    return result;
}
