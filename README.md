# AT-Command Parser in C

A lightweight, from-scratch **AT-Command Parser** written in C. This project reads text-based instructions (like `AT+LED=1`) one letter at a time—just like data coming from a serial UART port or modem—figures out what action is being requested, and runs the matching function.

---

## How It Works (The Big Picture)

1. **Mock UART Stream (The Sender):** Sends raw command text one character at a time (`'A'`, `'T'`, `'+'`, `'L'`, `'E'`, `'D'`, `'='`, `'1'`, `'\r'`, `'\n'`).
2. **Circular Buffer (Short-Term Memory):** Catches every incoming letter so nothing gets lost even when data arrives in bursts or wraps around the buffer.
3. **Line Buffer (Sentence Builder):** Pops letters out of the circular buffer and collects them into a flat `char` array until it sees `\r\n`, then adds `'\0'` to turn it into a proper C string.
4. **Command Parser (The Brain):** Uses pointers to read the command name (`+LED`), check the operator (`=?`, `?`, `=`, or none), and extract any arguments (`1`).
5. **Command Handlers (The Muscles):** Looks up the command in an `at_command_t` struct table and executes the right function through a function pointer (such as turning an LED ON or OFF).

```text
[ Mock Data ] ──► [ Circular Buffer ] ──► [ Line Buffer ] ──► [ Pointer Parser ] ──► [ Handler Function ]
  1 byte at         Stores bytes so       Collects until        Splits Name,           Runs matching action
   a time            none get lost         \r\n + adds \0        Operator & Args        (e.g., led_handler)
```

---

## Supported AT Command Types

Every valid command starts with `AT`, ends with `\r\n`, and matches one of four operators:

| Type | Operator | Syntax Example | What It Does |
| :--- | :--- | :--- | :--- |
| **Test** | `=?` | `AT+LED=?` | Checks if the command is supported and what values are allowed. |
| **Read** | `?` | `AT+LED?` | Asks for the current state or value. |
| **Write** | `=` | `AT+LED=1` | Sets a new value or passes arguments to the command. |
| **Execute** | *(none)* | `AT+RST` | Runs an action that does not need any arguments. |

---

## Key C Concepts Practiced

* **Pointer Arithmetic:** Walking strings with `char *` pointers to split command names and arguments without using `strtok()`.
* **Circular Buffer Integration:** Safely pushing and popping bytes between a ring buffer and a linear line buffer.
* **Structs & Function Pointers (`typedef`):** Mapping command strings to callback functions inside a reusable `at_command_t` lookup table instead of long `if / else` chains.
* **Edge-Case Handling:**
  * Buffer-full draining while receiving continuous data streams.
  * Split/incomplete commands arriving in separate chunks without `\r\n`.
  * Syntax validation for missing command names or invalid trailing characters.
* **Multi-File Structure:** Separating headers (`.h`), core implementation (`.c`), and test runners cleanly.

---

## Project Structure

```text
at-command-parser/
├── include/
│   ├── cir_buffer.h      # Circular buffer struct and function declarations
│   └── parser.h          # Command types, at_command_t struct, and parser API
├── src/
│   ├── cir_buffer.c      # Pointer-based circular buffer implementation
│   └── parser.c          # Line assembler, pointer tokenizer, and dispatcher
├── main.c.               # Mock UART test cases and command handler functions 
│         
└── README.md
```

---

## How to Compile and Run

From the root folder of the project, compile all `.c` files together using `gcc`:

```bash
gcc -Wall -Wextra -Iinclude src/*.c main.c -o parser_test
```

Run the executable:

```bash
# macOS
./parser_test
```

