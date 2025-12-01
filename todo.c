#include <stdio.h>
#include <stdlib.h>

#include "buffer.h"

void todo_list_print(buffer_t *buffer) {
  line_t *current_line = buffer->first_line;
  char_t *current_char = NULL;
  size_t index = 0;
  while(current_line != NULL) {
    printf("%lu - ", index++);
    current_char = current_line->first_char;
    while(current_char != NULL) {
      putchar(current_char->value);
      current_char = current_char->next_char;
    }
    putchar('\n');
    current_line = current_line->next_line;
  }
}

int main(void){
  FILE *file = fopen("todo.md", "w");
  fclose(file);
  buffer_t *todo_list = buffer_from_file("todo.md");
  char opt;
  char text[512];
  size_t number;
  while(opt != 'q') {
    system("clear");
    printf(
        "---------\n"
        "TODO LIST\n"
        "---------\n"
        );
    todo_list_print(todo_list);
    printf(
        "---------\n"
        " a. add  \n"
        " d. done \n"
        " q. quit \n"
        "---------\n"
        "option: "
        );
    fgets(text, 512, stdin);
    opt = text[0];
    if(opt == 'a') {
      printf("task: ");
      fgets(text, 512, stdin);
      number = 0;
      while(text[number]!='\n')number++;
      text[number] = '\0';
      buffer_append(todo_list, line_create_text(text));
    }
    if(opt == 'd') {
      printf("index: ");
      fgets(text, 512, stdin);
      sscanf(text, "%lu", &number);
      if(number>=todo_list->length) continue;
      line_t *current_line = todo_list->first_line;
      while(number-- > 0)
        current_line = current_line->next_line;
      if(current_line->next_line == NULL)
        todo_list->last_line = current_line->prev_line;
      else
        current_line->next_line->prev_line = current_line->prev_line;
      if(current_line->prev_line == NULL)
        todo_list->first_line = current_line->next_line;
      else
        current_line->prev_line->next_line = current_line->next_line;
      line_delete(current_line);
      todo_list->length--;
    }
  }
  buffer_save_file(todo_list, "todo.md");
  buffer_delete(todo_list);
  return 0;
}
