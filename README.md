*This project has been created as part of the 42 curriculum by edolemai.*

# get_next_line

## Description

`get_next_line` is a C function that returns **one line at a time** from a file descriptor.

```c
char	*get_next_line(int fd);
```

Each call returns the next line read from `fd`, including the terminating `\n`
(except for the last line if the file does not end with one).
When there is nothing left to read, or if an error occurs, it returns `NULL`.

The goal of the project is to learn how **static variables** work in C: the function
has to remember what it already read between two calls, without using any global variable.

It works with regular files, with the standard input, and with any value of `BUFFER_SIZE`
(from `1` to very large values such as `10000000`).

**Bonus part:**
- only **one** static variable is used;
- several file descriptors can be read **at the same time** (e.g. fd 3, then fd 4, then fd 3 again)
  without mixing their content.

## Instructions

### Files

| Part      | Files |
|-----------|-------|
| Mandatory | `get_next_line.c`, `get_next_line_utils.c`, `get_next_line.h` |
| Bonus     | `get_next_line_bonus.c`, `get_next_line_utils_bonus.c`, `get_next_line_bonus.h` |

### Compilation

The function is meant to be compiled together with your own program (`main.c` here):

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c
```

Bonus version:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line_bonus.c get_next_line_utils_bonus.c
```

`BUFFER_SIZE` is the number of bytes read by each call to `read()`.
If the `-D BUFFER_SIZE=n` flag is omitted, a default value of `1000` is used.

### Usage example

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("file.txt", O_RDONLY);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

Each returned line is allocated with `malloc` and **must be freed** by the caller.

## Algorithm

### Overview

The function keeps a **static string called `stash`**. It contains the characters that were
already read from the file but not returned yet. On each call:

1. **Allocate a buffer** of `BUFFER_SIZE + 1` bytes with `malloc`.
2. **Read until the stash contains a `\n`** (`ft_read_loop`):
   - `read()` up to `BUFFER_SIZE` bytes into the buffer and add a `\0` at the end;
   - append the buffer to the stash with `ft_strjoin`, then free the old stash;
   - stop as soon as a `\n` is found in the stash.
3. **Extract the line** (`ft_checkline`):
   - the line is everything from the start of the stash up to and including the `\n`;
   - the rest (after the `\n`) becomes the new stash for the next call.
4. **End of file or error** (`ft_checkstash`):
   - `read()` returns `-1` → free the stash and return `NULL`;
   - `read()` returns `0` and the stash is empty → free it and return `NULL`;
   - `read()` returns `0` and the stash still has characters → return them as the last line
     (a line without `\n`) and reset the stash to `NULL`.
5. **Free the buffer** and return the line.

Example with `BUFFER_SIZE = 4` and a file containing `"abc\ndef"`:

| Call | `read()` | stash before extraction | returned line | stash after |
|------|----------|-------------------------|---------------|-------------|
| 1    | `"abc\n"` | `"abc\n"`              | `"abc\n"`     | `NULL`      |
| 2    | `"def"`, then `0` (EOF) | `"def"`  | `"def"`       | `NULL`      |
| 3    | `0` (EOF) | empty                  | `NULL`        | `NULL`      |

### Why this algorithm

- **Read as little as possible:** the function stops reading as soon as a full line is in the
  stash, as required by the subject. It never reads the whole file at once.
- **Static variable:** the stash is the only way to keep the characters read "too far"
  (after the `\n`) for the next call, without a global variable.
- **Buffer on the heap, not on the stack:** a local array `char buffer[BUFFER_SIZE + 1]`
  would live on the stack, which is limited (8 MB by default on Linux). With
  `BUFFER_SIZE=10000000` (10 MB) the program would crash. `malloc` uses the heap, which has no
  such limit, so any `BUFFER_SIZE` works. The buffer is freed at the end of every call.
- **No memory leak:** every exit path frees what is no longer needed, and the stash is set to
  `NULL` once the file is fully read.

**Trade-off:** with a very small `BUFFER_SIZE` (e.g. `1`), the stash is copied again for every
byte read (`ft_strjoin`), so reading a very long line is slower. This is acceptable for this
project and keeps the code simple.

### Bonus: multiple file descriptors

The single static variable becomes an **array of stashes**, one per file descriptor:

```c
static char	*stash[OPEN_MAX];
```

`stash[fd]` stores the leftover of each `fd` separately, so reading alternately from several
file descriptors never mixes their content. `fd` values outside `[0, OPEN_MAX[` return `NULL`.

## Resources

- [`read(2)` — Linux manual page](https://man7.org/linux/man-pages/man2/read.2.html)
- [`open(2)` — Linux manual page](https://man7.org/linux/man-pages/man2/open.2.html)
- [Storage duration and static variables — cppreference](https://en.cppreference.com/w/c/language/storage_duration)
- [Static variable — Wikipedia](https://en.wikipedia.org/wiki/Static_variable)
- [Valgrind Quick Start Guide](https://valgrind.org/docs/manual/quick-start.html)

### Use of AI

An AI assistant (Claude) was used **after** the function was written, for:

- **Testing:** running the Norm, compiling with several `BUFFER_SIZE` values, reading from
  stdin, and checking memory leaks with Valgrind.
- **Drafting this README**, which I then reviewed.
