#include "builtins.h"
#include <cstdlib>
#include <unistd.h>
#include <cstdio>

bool isBuiltin(const Command &cmd)
{
    return cmd.name == "cd" || cmd.name == "export" || cmd.name == "unset";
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
    if (cmd.name == "export")
    {
        if (cmd.arguments.empty())
        {
            fprintf(stderr, "export: usage: export NAME=value\n");
            return 1;
        }
        int status = 0;
        for (size_t i = 0; i < cmd.arguments.size(); ++i)
        {
            const std::string &arg = cmd.arguments[i];
            size_t eq = arg.find('=');
            if (eq == std::string::npos || eq == 0)
            {
                fprintf(stderr, "export: usage: export NAME=value\n");
                status = 1;
                continue;
            }
            setenv(arg.substr(0, eq).c_str(), arg.substr(eq + 1).c_str(), 1);
        }
        return status;
    }
    if (cmd.name == "unset")
    {
        for (size_t i = 0; i < cmd.arguments.size(); ++i)
        {
            unsetenv(cmd.arguments[i].c_str());
        }
        return 0;
    }
    return 1;
}