#ifndef BUILTINS_H
#define BUILTINS_H
#include "parser.h"

// Returns true if the command is a builtin (like cd)
bool isBuiltin(const Command &cmd);

// Runs the builtin command (Returns 0 on success or 1 on failure)
int runBuiltin(const Command &cmd);

#endif
