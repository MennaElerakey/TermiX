# TermiX

A small Unix shell written in C++ on Linux, built as an Operating Systems course project.

## Features

- Interactive prompt (`TermiX> `)
- Parsing of a command line into a command name and its arguments
- Execution of external commands with fork, execvp and waitpid
- Built-in commands: `cd` and `exit`
- Background execution with `&`
- Input redirection (`<`) and output redirection (`>`)
- Pipes (`|`), including pipelines with more than two commands
- Signals: the shell ignores SIGINT (Ctrl+C), running programs get the default behavior back, and SIGCHLD is used to clean up finished background jobs
- Environment variables: `$VAR` and `${VAR}` expansion, `export` and `unset` (works with `$PATH`)

## Build, run and test

    make          # build the program
    ./termix      # run the shell
    make test     # run the smoke tests
    make clean    # remove build files

## Examples

    TermiX> ls -l
    TermiX> cd /tmp
    TermiX> echo hello > out.txt
    TermiX> cat < out.txt
    TermiX> ls | grep cpp | wc -l
    TermiX> sleep 5 &
    TermiX> exit

## How it works

    user input -> parser -> executor -> fork + execvp + waitpid -> output

- `parser` splits a line into a `Command`: name, arguments, input file, output file and background flag.
- `executor` creates child processes with `fork`, sets up redirection and pipes with `dup2` and `pipe`, then runs the program with `execvp`.
- `cd` is a built-in because a child process cannot change the directory of the shell.

## Layout

    include/   headers: parser.h, executor.h, builtins.h
    src/       sources: main.cpp, parser.cpp, executor.cpp, builtins.cpp
    tests/     smoke.sh (automatic tests)
    Makefile   build rules

## Limitations

- No quoting (a quoted string with spaces is split into separate words).
- No `>>` (append) redirection.
- No job control (fg, bg, jobs) and no command history.
- A variable's value is not split into words after expansion.
