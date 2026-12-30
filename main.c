#include "include/cir_buff.h"
#include "include/parser.h"
#include "stdio.h"
#include <stddef.h>

int main() {

  uint8_t raw_storage[64];
  CircularBuffer rx_cb;
  cir_buffer_init(&rx_cb, raw_storage, sizeof(raw_storage));

  char line_buffer[64];

  const char *mock_uart_stream = "AT+LED=?\r\n"
                                 "AT+LED=1\r\n"
                                 "AT+LED?\r\n"
                                 "AT+RST\r\n";

  for (const char *ptr = mock_uart_stream; *ptr != '\0'; ptr++) {
    process_tx_buffer(&rx_cb, line_buffer, sizeof(line_buffer), *ptr);
  }

  process_rx_buffer(&rx_cb, line_buffer, sizeof(line_buffer));
  return 0;
}