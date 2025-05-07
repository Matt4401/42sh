/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** alias
*/

#ifndef ALIAS_H_
    #define ALIAS_H_

    #include <stdbool.h>

    #define ALIAS_FILE ".42alias"

typedef struct alias_s {
    char *name;
    char *value;
    struct alias_s *next;
} alias_t;

// Alias
alias_t *create_alias(const char *name, const char *value);
void add_alias(alias_t **head, const char *name, const char *value);
void list_aliases(const alias_t *head);
const char *get_alias_value(const alias_t *head, const char *name);

// Unalias
void remove_alias(alias_t **head, const char *name);

// Substitution
void subsitute_aliases(char *input, alias_t *alias_list);

// File operations
void load_aliases(alias_t **alias_list);

#endif /* !ALIAS_H_ */
