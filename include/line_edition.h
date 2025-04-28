/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** line_edition
*/

#ifndef LINE_EDITION_H_
    #define LINE_EDITION_H_

// Input edition
void delete_character(char *input, int *length, int *cursor_pos);
void insert_character(char *input, int *length, int *cursor_pos, char c);

// Cursor movement
void handle_escape_sequence(int *cursor_pos, int length);

#endif /* !LINE_EDITION_H_ */
