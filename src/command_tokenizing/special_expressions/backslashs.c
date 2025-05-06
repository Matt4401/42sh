/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** backslashs
*/

#include <stdlib.h>
#include <string.h>

#include "special_expressions.h"

const backslashs_t backslashs_table[] = {
    { 'n', BS_NEWLINE },
    { 't', BS_TAB },
    { 'r', BS_CARRIAGERETURN },
    { 'b', BS_BACKSPACE },
    { 'a', BS_BELL },
    { 'f', BS_FORMFEED },
    { 'v', BS_VERTICALTAB },
    { '\\', BS_BACKSLASH },
    { '"', BS_DOUBLEQUOTE },
    { '\'', BS_SINGLEQUOTE },
    { '0', BS_NULL },
};

static char get_backslashs_replacement(char c)
{
    size_t table_size = sizeof(backslashs_table) / sizeof(backslashs_t);

    for (size_t i = 0; i < table_size; i++) {
        if (backslashs_table[i].patern == c)
            return backslashs_table[i].replacement;
    }
    return 0;
}

static void process_backslash_sequence(backslash_ctx_t *ctx)
{
    char mapped;

    if (ctx->input[ctx->i] == BS_BACKSLASH && ctx->i + 1 < ctx->len) {
        mapped = get_backslashs_replacement(ctx->input[ctx->i + 1]);
        if (mapped != 0) {
            ctx->result[ctx->j] = mapped;
            ctx->j++;
            ctx->i++;
        } else {
            ctx->result[ctx->j] = BS_BACKSLASH;
            ctx->j++;
            ctx->result[ctx->j] = ctx->input[ctx->i + 1];
            ctx->j++;
            ctx->i++;
        }
    } else {
        ctx->result[ctx->j] = ctx->input[ctx->i];
        ctx->j++;
    }
}

static backslash_ctx_t init_ctx_struct(char *input, int len, char *result)
{
    backslash_ctx_t ctx = {
        .input = input,
        .result = result,
        .len = len,
        .i = 0,
        .j = 0
    };

    return ctx;
}

char *manage_backslashs(const char *input)
{
    size_t len = strlen(input);
    char *result = malloc(len + 1);
    backslash_ctx_t ctx;

    if (!result)
        return NULL;
    ctx = init_ctx_struct(strdup(input), len, result);
    for (; ctx.i < ctx.len; ctx.i++) {
        process_backslash_sequence(&ctx);
    }
    ctx.result[ctx.j] = '\0';
    free(ctx.input);
    return ctx.result;
}
