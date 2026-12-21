# TermiX

A small Unix shell written in C++ on Linux, built as an Operating Systems course project.

## Features

- Interactive prompt showing the current directory
- Parsing of a command line into a command name and its arguments
- Execution of external commands (fork + execvp + waitpid)
- Built-ins: cd, pwd, exit
- Background execution with &
- Output redirection (> and >>) and input redirection (<)
- Pipes (|), including multi-stage pipelines
- Signals: the shell ignores SIGINT, children get the default back, SIGCHLD reaps finished children

## Build

    make

## Run

    ./termix

## Layout

    include/   headers (parser, executor, builtins, shell)
    src/       sources (main, parser, executor, builtins, shell)
    tests/     test scripts (optional)

## Status

Stages 1-5 done. Stage 6 (tests, README, GitHub) in progress.
