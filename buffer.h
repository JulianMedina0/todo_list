#ifndef BUFFER_H
#define BUFFER_H

#include <stddef.h>

typedef struct char_t {
  char value;
  struct char_t *prev_char,
                *next_char;
} char_t;

typedef struct line_t {
  size_t length;
  char_t *first_char,
         *last_char;
  struct line_t *prev_line,
                *next_line;
} line_t;

typedef struct {
  size_t length;
  line_t *first_line,
         *last_line;
} buffer_t;

char_t *char_create(char c);
line_t *line_create();
line_t *line_create_text(char *text);
buffer_t *buffer_create();

line_t *buffer_append(buffer_t *buffer, line_t *line);
line_t *buffer_pop(buffer_t *buffer);
char_t *line_append(line_t *line, char_t *ch);

buffer_t *buffer_from_file(char *file_path);

void line_delete(line_t *line);
void buffer_delete(buffer_t *buffer);

void buffer_print(buffer_t *buffer);
void buffer_save_file(buffer_t *buffer, char *file_path);

#endif
