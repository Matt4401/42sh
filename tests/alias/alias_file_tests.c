/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** alias_file_tests
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "alias.h"

static void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(load_aliases, valid_alias_file, .init = redirect_all_std)
{
    alias_t *alias_list = NULL;
    FILE *file = fopen(".42alias", "w");
    fprintf(file, "alias ll='ls -l'\n");
    fprintf(file, "alias gs='git status'\n");
    fclose(file);

    load_aliases(&alias_list);

    remove(".42alias");
    while (alias_list) {
        alias_t *tmp = alias_list;
        alias_list = alias_list->next;
        free(tmp->name);
        free(tmp->value);
        free(tmp);
    }
}

Test(load_aliases, invalid_alias_file, .init = redirect_all_std)
{
    alias_t *alias_list = NULL;

    FILE *file = fopen(".42alias", "w");
    fprintf(file, "alias ll=\n");
    fprintf(file, "alias =value\n");
    fprintf(file, "invalid line\n");
    fclose(file);

    load_aliases(&alias_list);

    cr_assert_not_null(alias_list);

    remove(".42alias");
}

Test(load_aliases, missing_alias_file, .init = redirect_all_std)
{
    alias_t *alias_list = NULL;

    remove(".42alias");

    load_aliases(&alias_list);

    cr_assert_not_null(alias_list);
}