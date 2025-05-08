/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** history header
*/

#ifndef HISTORY_H
    #define HISTORY_H

    #define NB_RECORDS_TO_PRINT 100

    #include <time.h>

typedef struct history_record {
    char *line;
    time_t execution_time;
    struct history_record *previous;
    struct history_record *next;
} history_record_t;

typedef struct {
    history_record_t **records;
    int nb_records;
} history_t;

history_t *create_history(void);
void add_history_record(history_t *history, const char *command);
void free_history(history_t *history);
char *handle_history_substitution(const char *input, history_t *history);
char *get_last_history_line(history_t *history);
char *get_history_line_by_index(history_t *history, const char *pattern);
char *get_history_line_by_string(history_t *history, const char *pattern);

history_record_t *get_previous_history_record(history_record_t *current);
history_record_t *get_next_history_record(history_record_t *current);

#endif //HISTORY_H
