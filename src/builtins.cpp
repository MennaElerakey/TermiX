#include "builtins.h"
#include <cstdlib>
#include <unistd.h>
#include <cstdio>

bool isBuiltin(const Command &cmd)
{
    return cmd.name == "cd";
}

int runBuiltin(const Command &cmd)
{
    if (cmd.name == "cd")
    {
        const char *path;
        if (cmd.arguments.empty())
        {
            path = getenv("HOME");
        }
        else
        {
            path = cmd.arguments[0].c_str();
        }
        if (chdir(path) != 0)
        {
            perror("cd");
            return 1;
        }
        return 0;
    }
    return 1;
}