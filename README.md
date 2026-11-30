*This activity has been created as part of the 42 curriculum by balbaras.*

# Get Next Line

## Description

**Get Next Line** is a project from the 42 curriculum.

The goal of this project is to create a function that reads a file or input stream one line at a time.

The function returns one line on each call, including the newline character (`\n`) if it exists. It continues reading from where it stopped until the end of the file is reached.

This project helps develop a better understanding of:

- File descriptors.
- File reading using `read()`.
- Static variables.
- Dynamic memory allocation.
- String manipulation and memory management.

## Instructions

### Compilation

Compile the source files using:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c main.c -o gnl
```

You can change `BUFFER_SIZE` to test different reading sizes.

### Execution

Run the compiled program:

```bash
./gnl
```

To test the function, create a `main.c` file that opens a file and repeatedly calls `get_next_line()` until it returns `NULL`.

### Function Prototype

```c
char *get_next_line(int fd);
```

### Return Value

- Returns the next line read from the file descriptor.
- Returns `NULL` when there is nothing left to read or when an error occurs.

## Algorithm Explanation

### Selected Algorithm: Static Buffer and Dynamic String Accumulation

The algorithm uses a static variable to preserve the remaining data between function calls.

Instead of reading the entire file at once, the function reads data in small chunks using `read()`.

### How It Works

1. **Read:** Read a chunk of data from the file descriptor using `read()` and the defined `BUFFER_SIZE`.
2. **Store:** Append the newly read data to the previously stored content.
3. **Search:** Check whether the accumulated string contains a newline character (`\n`).
4. **Extract:** If a newline is found, extract the line up to and including the newline character.
5. **Save:** Keep the remaining characters in the static variable for the next function call.
6. **Repeat:** If no newline is found, continue reading until a newline or the end of the file is reached.
7. **Return:** Return the extracted line. When no more data is available, return `NULL`.

### Why This Algorithm?

This algorithm was selected because it allows the function to read files efficiently without loading the entire file into memory.

Using a static variable makes it possible to preserve unread data between function calls.

Reading in chunks also makes the function work with different `BUFFER_SIZE` values and handle lines of different lengths.

## Resources

The following resources were useful for understanding the concepts and learning how to implement this project:

- **Notion:** [Get Next Line Guide](https://app.notion.com/p/get_next_line-2e6cad85aeea80d49661d3a12ce322be?source=copy_link)
- **YouTube:** [Get Next Line Tutorial 1](https://youtu.be/Hm5Jc7ajZsk)
- **YouTube:** [Get Next Line Tutorial 2](https://youtu.be/OngGUoENgWo) 

### AI Usage

AI was used as a learning assistant during this project.

It helped me with:
- Explaining unclear programming concepts and helping me understand how they work.
- Reviewing my code and checking whether my implementation approach was correct.
- Pointing out mistakes and explaining what needed to be fixed without modifying the code for me.
- Guiding me toward understanding and solving problems independently instead of providing ready-made solutions.

AI was mainly used to improve my understanding of the concepts and help me learn how to identify and fix my own mistakes.