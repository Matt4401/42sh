/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** question_mark
*/
#include "shell_context.h"
#include "special_expressions.h"
#include "globbings.h"

static void handle_glob_error(int glob_status, const char *command)
{
    if (glob_status == GLOB_NOMATCH) {
        printf("%s: No match.\n", command);
        return;
    }
}

void free_result_array(char **result, int i)
{
    for (int j = 0; j < i; j++) {
        free(result[j]);
    }
    free(result);
}

static char **extract_glob_results(glob_t *globbuf)
{
    char **result = malloc(sizeof(char *) * (globbuf->gl_pathc + 1));
    size_t i;

    if (result == NULL) {
        globfree(globbuf);
        return NULL;
    }
    for (i = 0; i < globbuf->gl_pathc; i++) {
        result[i] = strdup(globbuf->gl_pathv[i]);
        if (result[i] == NULL) {
            free_result_array(result, i);
            globfree(globbuf);
            return NULL;
        }
    }
    result[i] = NULL;
    return result;
}

char **handle_globbings(const char *pattern, const char *command,
    bool show_error)
{
    glob_t globbuf;
    char **result;
    int glob_status;

    if (strcmp(pattern, "$?") == 0)
        return NULL;
    glob_status = glob(pattern, GLOB_BRACE, NULL, &globbuf);
    if (glob_status != 0) {
        if (show_error)
            handle_glob_error(glob_status, command);
        return NULL;
    }
    result = extract_glob_results(&globbuf);
    globfree(&globbuf);
    return result;
}
