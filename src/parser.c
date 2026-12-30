#include "../include/parser.h"
#include "stdio.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

int led_handler() { return 0; }
int reset_handler() { return 0; }

// CMD Table Array
const at_command_t cmd_table[] = {{"+LED", led_handler},
                                  {"+RST", reset_handler}};
const size_t table_size = sizeof(cmd_table) / sizeof(cmd_table[0]);

int at_parse_line(const char *lin_buffer,
                  const at_command_t *
                      table, //*table is a pointer to array of at_command_t type
                  size_t table_size) {

  // Helper Variables
  int ret_type = 0;
  int size_of_command = 0;

  // argument extractor
  int values[10] = {0};
  int *values_ptr = NULL;
  int no_of_values = 0;

  // Pointers
  const char *prefex = lin_buffer;
  const char *cursor = prefex + 2;

  // AT command detection
  if ((*prefex == 'A' || *prefex == 'a') &&
      (*(prefex + 1) == 'T' ||
       *(prefex + 1) == 't')) { // Checking if the command is valued
    for (cursor = prefex + 2;
         *cursor != '=' && *cursor != '?' && *cursor != '\0';
         cursor++) { // Traversing the to extract the command string (what
                     // hardware command it is)
      size_of_command++;
    }
    if (size_of_command == 0) {
      return -1;
    }

    switch (*cursor) {
    case '=':
      if (*(cursor + 1) == '?' && *(cursor + 2) == '\0') {
        ret_type = AT_TYPE_TEST; // TEST
      } else {
        ret_type = AT_TYPE_WRITE; // WRITE OR SET
        cursor++;
        for (values_ptr = values; *cursor != '\0' && no_of_values < 9;
             cursor++) {
          *values_ptr = *cursor;
          no_of_values++;
          values_ptr++;
        }
      }
      break;
    case '?':
      ret_type = AT_TYPE_READ; // READ
      break;
    case '\0':
      ret_type = AT_TYPE_EXECUTE; // EXECUTE
      break;
    default:
      ret_type = AT_NOT_FOUND; // NOT FOUND
      break;
    }
  } else {
    return -1;
  }

  switch (ret_type) {
  case 0:
    printf("Type: AT_TYPE_TEST\n");
    break;
  case 1:
    printf("Type: AT_TYPE_READ\n");
    break;
  case 2:
    printf("Type: AT_TYPE_WRITE\n");
    break;
  case 3:
    printf("Type: AT_TYPE_EXECUTE\n");
    break;
  }

  const char *argu = NULL;
  if (ret_type == AT_TYPE_WRITE) {
    argu = cursor + 1; // skipping the = sign
    printf("Arguments: %s\n", argu);
  }

  for (size_t i = 0; i < table_size;
       i++) { // Loop on at_command_t array table to check the valid match
    if ((strncmp(prefex + 2, table[i].name, size_of_command)) ==
            0 && // founding the given command in the buffer in table
        table[i].name[size_of_command] == '\0') {
      if (table[i].handle !=
          NULL) { // Checking if the function pointer does not point to NULL
        return table[i].handle(ret_type,
                               argu); // Calling the functionr related to
                                      // command name through function pointer
      }

      return -1;
    }
  }

  return 1;
}

void process_rx_buffer(CircularBuffer *cb, char *line_buffer, size_t len) {
  static size_t index = 0;
  uint8_t ch;

  printf("\n");

  while (!isEmpty(cb)) {
    pop(cb, &ch);
    if (ch == '\r') {
      continue;
    }

    if (ch == '\n') {
      if (index > 0) {
        line_buffer[index] = '\0';
        at_parse_line(line_buffer, cmd_table, table_size);
        index = 0;
      }
    } else {
      if (index < len - 1) {
        line_buffer[index++] = (char)ch;
      } else {
        index = 0;
      }
    }

    if (ch != '\r' && ch != '\n') {
      printf("Element getting popped: %c\n", ch);
    }
  }
}

void process_tx_buffer(CircularBuffer *cb, char *line_buffer, size_t len,
                       char ch) {
  if (isFull(cb)) {
    process_rx_buffer(cb, line_buffer, len);
  }

  push(cb, (uint8_t)ch);
  if (ch != '\n') {
    printf("Element getting pushed: %c\n", ch);
  }
}
