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
    #define CTRL_T '\x14'
    #define CTRL_W '\x17'
    #define MOVE_CURSOR_LEFT "\x1b[D"
    #define MOVE_CURSOR_RIGHT "\x1b[C"
    #define CLEAR_LINE "\x1b[2K\r"
    #define CLEAR_LINE_END "\x1b[K"

typedef void (*control_key_handler_t)(char *input,
    int *length, int *cursor_pos);

typedef struct {
    char key;
    control_key_handler_t handler;
} control_key_handler_entry_t;

// Input edition
void delete_character(char *input, int *length, int *cursor_pos);
void insert_character(char *input, int *length, int *cursor_pos, char c);

// Cursor movement
void handle_escape_sequence(int *cursor_pos, int length);
void move_cursor_to_start(int *cursor_pos);
void move_cursor_to_end(int *cursor_pos, int length);

#endif /* !LINE_EDITION_H_ */
