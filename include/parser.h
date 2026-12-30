#ifndef PARSER_C
#define PARSER_C
#include "cir_buff.h"
#include "stdlib.h"
#define LEN 64

typedef enum {
  AT_TYPE_TEST,    //-- =? -- : What values are allowed for this comanad
  AT_TYPE_READ,    //-- ? --What are the current values right now
  AT_TYPE_WRITE,   //-- = --Set this command to value after =
  AT_TYPE_EXECUTE, //--   --Run this action right now,
  AT_NOT_FOUND,
} at_cmd_type_t;

// Handles for Function Pointer
int led_handler();
int reset_handler();

typedef int (*at_command)(
    at_cmd_type_t type,
    const char *args); // Function Pointer data type under
                       // the name of at_command which takes two arguments,
                       // first if the command type and then arguments required

typedef struct {
  const char *name;  // Read only for Command Name
  at_command handle; // Function Pointer
} at_command_t;

int at_parse_line(const char *line_buffer, const at_command_t *table,
                  size_t table_size);

void process_rx_buffer(CircularBuffer *cb, char *line_buffer, size_t len);
void process_tx_buffer(CircularBuffer *cb, char *line_buffer, size_t len,
                       char ch);

#endif
