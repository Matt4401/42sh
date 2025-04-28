/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** question_mark
*/
#include "shell_context.h"
#include "special_expressions.h"
#include "globbings.h"

bool matches_question_mark(const char *filename, const char *pattern)
{
    if (strlen(filename) != strlen(pattern))
        return false;
    for (int i = 0; pattern[i] != '\0'; i++) {
        if (pattern[i] != '?' && pattern[i] != filename[i])
            return false;
    }
    return true;
}

void add_to_matching_list(question_mark_t *list, const char *filename)
{
    question_mark_node_t *node = malloc(sizeof(question_mark_node_t));

    if (node == NULL)
        return;
    node->filename = strdup(filename);
    if (node->filename == NULL) {
        free(node);
        return;
    }
    node->next = list->head;
    list->head = node;
}

question_mark_t *read_matching_files(DIR *dir, const char *pattern)
{
    struct dirent *entry;
    question_mark_t *list = malloc(sizeof(question_mark_t));

    if (list == NULL)
        return NULL;
    list->head = NULL;
    while (1) {
        entry = readdir(dir);
        if (entry == NULL)
            break;
        if (entry->d_name[0] == '.')
            continue;
        if (matches_question_mark(entry->d_name, pattern)) {
            add_to_matching_list(list, entry->d_name);
        }
    }
    return list;
}

static question_mark_t *get_matching_files(const char *pattern,
    const char *command, char *dir_path_out)
{
    DIR *dir;
    question_mark_t *list;
    const char *file_pattern = pattern;

    extract_path_and_pattern(pattern, dir_path_out, &file_pattern);
    dir = opendir(dir_path_out);
    if (dir == NULL) {
        return NULL;
    }
    list = read_matching_files(dir, file_pattern);
    closedir(dir);
    if (list == NULL || list->head == NULL) {
        printf("%s: No match.\n", command);
        free(list);
        return NULL;
    }
    return list;
}

static void free_question_mark_list(question_mark_t *list)
{
    question_mark_node_t *current = list->head;
    question_mark_node_t *next;

    while (current != NULL) {
        next = current->next;
        free(current->filename);
        free(current);
        current = next;
    }
    free(list);
}

static char **sort_results(char **result, int count)
{
    char *current;
    int j;

    for (int i = 1; i < count; i++) {
        current = result[i];
        for (j = i - 1; j >= 0 && strcmp(result[j], current) > 0; j--) {
            result[j + 1] = result[j];
        }
        result[j + 1] = current;
    }
    return result;
}

char **convert_list_to_array(question_mark_t *list, int *count,
    const char *path)
{
    question_mark_node_t *current = list->head;
    char **result;
    int i = 0;

    for (*count = 0; current != NULL; current = current->next)
        (*count)++;
    result = malloc(sizeof(char *) * (*count + 1));
    if (result == NULL) {
        free_question_mark_list(list);
        return NULL;
    }
    for (current = list->head; current != NULL; current = current->next) {
        result[i] = create_full_path(path, current->filename);
        i++;
    }
    result[i] = NULL;
    free_question_mark_list(list);
    if (*count > 1)
        sort_results(result, *count);
    return result;
}

char **handle_question_mark(const char *pattern, const char *command)
{
    question_mark_t *list;
    char **result;
    int count = 0;
    char *dir_path = malloc(strlen(pattern) + 1);

    if (strcmp(pattern, "$?") == 0)
        return NULL;
    list = get_matching_files(pattern, command, dir_path);
    if (list == NULL)
        return NULL;
    result = convert_list_to_array(list, &count, dir_path);
    free(dir_path);
    return result;
}
