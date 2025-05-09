/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** line_edition
*/

#ifndef LINE_EDITION_H_
    #define LINE_EDITION_H_

    #define CTRL_K '\x0B'
    #define CTRL_A '\x01'
    #define CTRL_E '\x05'
    #define CTRL_D '\x04'
    #define CTRL_U '\x15'
    #define CTRL_W '\x17'
    #define MOVE_CURSOR_LEFT "\x1b[D"
    #define MOVE_CURSOR_RIGHT "\x1b[C"
    #define CLEAR_LINE "\x1b[2K\r"
    #define CLEAR_LINE_END "\x1b[K"
    #define COLUMN_WIDTH 20
    #define MAX_CURRENT_WORD_LENGTH 256

    #include <stdbool.h>
    #include "history.h"

typedef void (*control_key_handler_t)(char *input,
    int *length, int *cursor_pos);

typedef struct {
    char key;
    control_key_handler_t handler;
} control_key_handler_entry_t;

typedef struct autocomplete_context {
    char *input;
    int *length;
    int *cursor_pos;
    bool *last_was_tab;
    char **paths;
    int path_count;
    char **matches;
    int match_count;
} autocomplete_context_t;

typedef struct navigation_context_s {
    autocomplete_context_t *ctx;
    history_t *history;
    history_record_t **current_position;
    bool *navigating;
    char *svd_ipt;
    int *svd_crsr_pos;
} navigation_context_t;

// Autocomplete
char **get_paths_from_env(int *path_count);
bool match_exists(char **matches,
    int match_count, const char *new_match);
void free_autocomplete_resources(autocomplete_context_t *ctx);
void handle_single_match(autocomplete_context_t *ctx,
    char *match, int word_start);
void handle_multiple_matches(autocomplete_context_t *ctx);
void autocomplete(autocomplete_context_t *ctx);

// Input edition
void delete_character(char *input, int *length, int *cursor_pos);
void insert_character(char *input, int *length, int *cursor_pos, char c);
void delete_character_at_cursor(char *input, int *length, int *cursor_pos);

// Cursor movement
void handle_escape_sequence(autocomplete_context_t *ctx, history_t *history);
void move_cursor_to_start(int *cursor_pos);
void move_cursor_to_end(int *cursor_pos, int length);
void handle_history_navigation(autocomplete_context_t *ctx,
    history_record_t *(*navigate)(history_record_t *), history_t *history);

// Process input
void handle_ctrl_d(char *input, int *length, int *cursor_pos);
void handle_ctrl_k(char *input, int *length, int *cursor_pos);
void handle_ctrl_u(char *input, int *length, int *cursor_pos);
void handle_ctrl_w(char *input, int *length, int *cursor_pos);
void handle_special_character(autocomplete_context_t *ctx, char c);
bool handle_newline(char *input, int *length, char c);
void handle_printable_character(char *input,
    int *length, int *cursor_pos, char c);

#endif /* !LINE_EDITION_H_ */
