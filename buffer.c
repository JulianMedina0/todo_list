#include "buffer.h"

#include "stdlib.h"
#include "stdio.h"

char_t *char_create(char c){
  char_t *ch = malloc(sizeof(char_t));
  ch->value = c;
  ch->prev_char =
  ch->next_char = NULL;
  return ch;
}

line_t *line_create(){
  line_t *line = malloc(sizeof(line_t));
  line->length = 0;
  line->first_char =
  line->last_char = NULL;
  line->prev_line =
  line->next_line = NULL;
  return line;
}

line_t *line_create_text(char *text) {
  line_t *line = line_create();
  while(*text != '\0'){
    line_append(line, char_create(*text));
    text++;
  }
  return line;
}

buffer_t *buffer_create(){
  buffer_t *buffer = malloc(sizeof(line_t));
  buffer->length = 0;
  buffer->first_line =
  buffer->last_line = NULL;
  return buffer;
}

line_t *buffer_append(buffer_t *buffer, line_t *line){
  if (buffer->length == 0) {
    buffer->first_line =
    buffer->last_line = line;
  } else {
    line->prev_line = buffer->last_line;
    buffer->last_line->next_line = line;
    buffer->last_line = line;
  }
  buffer->length++;
  return line;
}
char_t *line_append(line_t *line, char_t *ch){
  if (line->length == 0) {
    line->first_char =
    line->last_char = ch;
  } else {
    ch->prev_char = line->last_char;
    line->last_char->next_char = ch;
    line->last_char = ch;
  }
  line->length++;
  return ch;
}

line_t *buffer_pop(buffer_t *buffer) {
  line_t *line = buffer->last_line;
  if(buffer->length == 1) {
    buffer->first_line = buffer->last_line = NULL;
  } else {
    line->prev_line->next_line = NULL;
    buffer->last_line = line->prev_line;
  }
  buffer->length--;
  return line;
}

buffer_t *buffer_from_file(char *file_path) {
  FILE *file = fopen(file_path, "r");
  buffer_t *buffer = buffer_create();
  line_t *current_line = buffer_append(buffer, line_create());
  char c;
  while((c = fgetc(file)) && c != EOF) {
    if(c == '\n') {
      current_line = buffer_append(buffer, line_create());
    } else {
      line_append(current_line, char_create(c));
    }
  }
  line_delete(buffer_pop(buffer));
  fclose(file);
  return buffer;
}

void line_delete(line_t *line){
  char_t *current_char = line->first_char,
         *next_char = NULL;
  while(current_char != NULL) {
    next_char = current_char->next_char;
    free(current_char);
    current_char = next_char;
  }
  free(line);
}

void buffer_delete(buffer_t *buffer) {
  line_t *current_line = buffer->first_line,
         *next_line = NULL;
  while(current_line != NULL) {
    next_line = current_line->next_line;
    line_delete(current_line);
    current_line = next_line;
  }
  free(buffer);
}

void buffer_print(buffer_t *buffer) {
  line_t *current_line = buffer->first_line;
  char_t *current_char = NULL;
  while(current_line != NULL) {
    current_char = current_line->first_char;
    while(current_char != NULL) {
      putchar(current_char->value);
      current_char = current_char->next_char;
    }
    putchar('\n');
    current_line = current_line->next_line;
  }
}

void buffer_save_file(buffer_t *buffer, char *file_path) {
  FILE *file = fopen(file_path, "w");
  line_t *current_line = buffer->first_line;
  char_t *current_char = NULL;
  while(current_line != NULL) {
    current_char = current_line->first_char;
    while(current_char != NULL) {
      putc(current_char->value, file);
      current_char = current_char->next_char;
    }
    putc('\n', file);
    current_line = current_line->next_line;
  }
}
