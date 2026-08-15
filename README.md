*This project has been created as part of the 42 curriculum by jzampier.*

# get_next_line

## Description

`get_next_line` is a 42 School project whose goal is to implement a function capable of reading a text file (or any readable file descriptor) **line by line**, without knowing in advance how many lines the file contains or how long each line is.

The core challenge is that the standard `read()` system call has no notion of "lines" — it only returns raw bytes, in chunks of whatever size you ask for (`BUFFER_SIZE`, fixed at compile time). The function must therefore keep track, between successive calls, of data that was already read from disk but not yet returned to the caller, and hand back exactly one line per call, regardless of whether `BUFFER_SIZE` is smaller than a line, larger than the whole file, or anything in between.

The mandatory part handles a single file descriptor at a time. The bonus part extends the function to correctly handle **multiple file descriptors interleaved** (e.g. reading alternately from two different files) without mixing up their data, using a single static structure indexed by `fd`.

## Instructions

### Compilation

The project is meant to be compiled together with the caller's source files, since `get_next_line` is provided as source, not as a pre-built library:

```bash
gcc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
    get_next_line.c get_next_line_utils.c main.c -o gnl
```

`BUFFER_SIZE` is not hardcoded inside the source; it must be passed at compile time with `-D BUFFER_SIZE=n`. The function is designed to behave correctly for any positive value of `n`, from `1` up to values larger than the file itself.

### Usage

```c
#include "get_next_line.h"

int main(void)
{
    int   fd;
    char *line;

    fd = open("some_file.txt", O_RDONLY);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

Each call returns a newly allocated string containing the next line (including the trailing `\n` when present) or `NULL` when the end of the file is reached or an error occurs. **The caller is responsible for freeing the returned line.**

## Algorithm

### Overview

The function relies on one `static` buffer (per file descriptor, in the bonus version) that persists across calls. This is what allows `get_next_line` to "remember" leftover data between one call and the next, even though the function itself has no parameters other than `fd`.

Each call to `get_next_line` goes through four stages:

1. **Fill** — `read_file` keeps calling `read(fd, ..., BUFFER_SIZE)` in a loop and appending each chunk to the static buffer, until either a `\n` is found inside the buffer or `read` returns `0`/`-1` (end of file or error). This is necessary because a single `read()` call is not guaranteed to return a full line: it might return less than one line (if `BUFFER_SIZE` is small) or several lines at once (if `BUFFER_SIZE` is large).
2. **Extract** — `extract_line` scans the buffer for the first `\n` and copies everything up to and including it into a new, independently allocated string. This is the string that gets returned to the caller.
3. **Save the remainder** — `get_rest` copies whatever comes after that `\n` into a new buffer, which replaces the static buffer for the next call, and frees the old, now fully-consumed buffer. If nothing is left, the static buffer is freed and reset to `NULL`, so the next call starts clean.
4. **Return** the line extracted in step 2.

### Why this approach

The main design decision was to **never keep more than one full "logical" buffer alive at a time** per file descriptor, and to always fully own (allocate/free) every intermediate string:

- Using a *static* buffer (instead of, say, a global array or a fixed-size local array) was chosen because it is the only standard-C mechanism that lets a function retain state between calls without changing its signature, which is imposed by the project. In the bonus version this becomes a static array/list indexed by `fd`, so each descriptor keeps its own independent leftover buffer — this is what allows reading from several files in an interleaved fashion without state from one `fd` corrupting another.
- Growing the buffer by repeated `read()` + `strjoin`, rather than trying to guess a "big enough" size upfront, was chosen because the function must work for **arbitrary file sizes and arbitrary `BUFFER_SIZE` values** — there is no upper bound known in advance, so the buffer has to grow incrementally and stop as soon as (and only as soon as) a full line is available, avoiding unnecessary reads past what's needed.
- Splitting the logic into small dedicated functions (`read_file`, `extract_line`, `get_rest`) rather than one large function was mainly driven by the 42 Norm (function length / variable count limits), but it also has the benefit of making each allocation's lifetime easy to reason about: each function either returns a freshly allocated string or `NULL`, and is responsible for freeing whatever input buffer it fully consumes. This made it possible to track down and fix memory leaks methodically (verified with `valgrind --leak-check=full`, `definitely lost: 0 bytes`) by checking, function by function, that every buffer that stops being referenced is freed exactly once.
- Complexity-wise, each byte of the file is read once and copied a bounded number of times (once into the read chunk, then merged into the growing buffer, then split into line/remainder) — so the overall cost stays linear in the size of the file, independent of `BUFFER_SIZE`, aside from the number of `read()` syscalls, which is inversely proportional to `BUFFER_SIZE`.

## Resources

- [`man 2 read`](https://man7.org/linux/man-pages/man2/read.2.html) — behavior and return values of the `read()` syscall, in particular partial reads and EOF/error handling.
- [`man 3 malloc`](https://man7.org/linux/man-pages/man3/malloc.3.html) / [`man 3 free`](https://man7.org/linux/man-pages/man3/free.3.html) — dynamic memory allocation rules used throughout the project.
- 42 Subject: get_next_line — the official project subject distributed via the intranet, defining the mandatory prototype, `BUFFER_SIZE` behavior, and bonus requirements.
- [Valgrind Quick Start / Memcheck manual](https://valgrind.org/docs/manual/quick-start.html) — used to detect and confirm the resolution of memory leaks during development.
- 42 Norm documentation (internal) — function length, variable count, and control-flow rules that shaped how the logic was split across `read_file`, `extract_line`, and `get_rest`.

### AI usage

AI (Claude, by Anthropic) was used exclusively during the **debugging phase**, after the core logic and structure of `get_next_line` had already been written independently. Specifically, it was used to:

- Analyze `valgrind --leak-check=full` output and identify the exact lines responsible for two memory leaks: (1) the previous buffer pointer being overwritten by `ft_strjoin` without being freed inside the read loop, and (2) the original buffer inside `get_rest` not being freed after its remainder was copied into a new string.
- Suggest and verify the specific one-line fixes (adding the missing `free()` calls) needed to resolve each leak, confirmed afterwards by re-running `valgrind`.

No AI-generated code was used for the core algorithm (`read_file`, `extract_line`, `get_rest`, `get_next_line` control flow) or for the project's logic — those were designed and written independently; AI assistance was limited to memory-leak diagnosis and the wording of parts of this documentation.