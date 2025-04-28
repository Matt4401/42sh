/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** substitution header
*/

#ifndef SUBTITUTION_H
    #define SUBTITUTION_H
    #include <stdio.h>
    #include <stdlib.h>
    #include <dirent.h>
    #include <string.h>
    #include <stdbool.h>
    #include <stddef.h>

typedef struct question_mark_node_s {
    char *filename;
    struct question_mark_node_s *next;
} question_mark_node_t;

typedef struct question_mark_s {
    question_mark_node_t *head;
} question_mark_t;

char **handle_question_mark(const char *pattern, const char *command);
bool matches_question_mark(const char *filename, const char *pattern);
void add_to_matching_list(question_mark_t *list, const char *filename);
question_mark_t *read_matching_files(DIR *dir, const char *pattern);
char **convert_list_to_array(question_mark_t *list, int *count,
    const char *path);

char **expand_globbing(const char *token, const char *command);

void extract_path_and_pattern(const char *pattern, char *dir_path_out,
    const char **file_pattern_out);
char *create_full_path(const char *path, const char *filename);

#endif // SUBTITUTION_H
