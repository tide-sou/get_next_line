*This project has been created as part of the 42 curriculum by tide-sou.*

# get_next_line

## Description

`get_next_line` is a C function that returns one line at a time from a file descriptor:

```c
char	*get_next_line(int fd);
```

Each call returns the next line, including its `\n`. The last line has no `\n` if the file does not end with one. The function returns `NULL` when there is nothing left to read or when an error occurs. The caller must `free` each returned line.

The goal of the project is to learn how static variables keep data between function calls.

The bonus version can read from several file descriptors in turn, using a single static variable.

| Part | Files |
|---|---|
| Mandatory | `get_next_line.c`, `get_next_line_utils.c`, `get_next_line.h` |
| Bonus | `get_next_line_bonus.c`, `get_next_line_utils_bonus.c`, `get_next_line_bonus.h` |

## Instructions

There is no installation step. Compile the files together with your own `main`.

Mandatory:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c -o gnl
```

Bonus:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line_bonus.c get_next_line_utils_bonus.c -o gnl_bonus
```

`BUFFER_SIZE` is the number of bytes requested from each `read`. It defaults to 42 if the `-D` flag is omitted.

Usage example:

```c
char	*line;

line = get_next_line(fd);
while (line)
{
	printf("%s", line);
	free(line);
	line = get_next_line(fd);
}
```

## Algorithm

`read` returns blocks of bytes, not lines. A block may hold part of a line or several lines, so the unused text must be kept for the next call. It is kept in a static array called `buff`, of size `BUFFER_SIZE + 1`, which is also the buffer passed to `read`.

Each call does four things:

1. **Read.** Copy the leftover text from `buff` into a heap string called `stash`. While `stash` has no `\n`, read up to `BUFFER_SIZE` bytes into `buff` and append them to `stash`. Stop at end of file or on error.
2. **Extract.** Copy from the start of `stash` up to and including the first `\n`, or up to the end if there is none.
3. **Save.** Copy the text that follows the line back into `buff`, then free `stash`.
4. **Return** the line.

On a read error, or when there is nothing left, `buff` is emptied and the function returns `NULL`.

### Why this approach

- It stops reading as soon as a `\n` is available, so the whole file is never loaded in advance.
- It works with any positive `BUFFER_SIZE` and with lines longer than the buffer.
- It works with standard input, since it never needs to move backwards in the file.
- `buff` is static, so a large `BUFFER_SIZE` does not overflow the stack.
- The only heap memory left after a call is the returned line, so stopping before the end of the file does not leak.

The trade-off is that `stash` is copied every time it grows, which is slow for very long lines with a very small `BUFFER_SIZE`.

### Bonus: multiple file descriptors

The single static variable gets a second dimension, `static char buff[FD_MAX][BUFFER_SIZE + 1]`, indexed by the file descriptor. Each descriptor has its own leftover text, so calls can be mixed freely. `FD_MAX` is 1024, or 16 when `BUFFER_SIZE` is above 65536 to keep the static memory reasonable. Descriptors of `FD_MAX` or higher are rejected with `NULL`.

## Resources

- [`read(2)` manual page](https://man7.org/linux/man-pages/man2/read.2.html)
- [`open(2)` manual page](https://man7.org/linux/man-pages/man2/open.2.html)
- [`malloc(3)` manual page](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [C storage duration and static variables](https://en.cppreference.com/w/c/language/storage_duration)
- [Norminette](https://github.com/42School/norminette)

### Use of AI

An AI assistant (Claude, by Anthropic) was used in this project:

- **Debugging:** reviewing the code and explaining errors such as use after free, buffer overflows and memory leaks.
- **Testing:** writing a test `main` and running compilation, Norminette and Valgrind checks.
- **Documentation:** writing this README.