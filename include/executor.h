#ifndef EXECUTOR_H
#define EXECUTOR_H
#include "parser.h"
#include <vector>

// Runs one command. Returns 0 if it succeeded, otherwise its exit status.
int executeCommand(const Command &cmd);

// Runs commands connected by pipes (cmd1 | cmd2 | ...). Returns the exit status of the last command.
int executePipeline(const std::vector<Command> &cmds);

#endif