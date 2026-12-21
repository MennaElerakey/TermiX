#include "executor.h"
#include <fcntl.h>
#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdio>

int executeCommand(const Command &cmd)
{
    std::vector<std::string> args;
    args.push_back(cmd.name);

    for (size_t i = 0; i < cmd.arguments.size(); ++i)
    {
        args.push_back(cmd.arguments[i]);
    }
    std::vector<char *> c_args;
    for (size_t i = 0; i < args.size(); ++i)
    {
        c_args.push_back(const_cast<char *>(args[i].c_str()));
    }
    c_args.push_back(nullptr);

    pid_t pid = fork();
    if (pid == 0)
    {
        if (!cmd.inputFile.empty())
        {
            int fd = open(cmd.inputFile.c_str(), O_RDONLY);
            if (fd < 0)
            {
                perror(cmd.inputFile.c_str());
                _exit(1);
            }
            dup2(fd, STDIN_FILENO);
            close(fd);
        }
        if (!cmd.outputFile.empty())
        {
            int fd = open(cmd.outputFile.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd < 0)
            {
                perror(cmd.outputFile.c_str());
                _exit(1);
            }
            dup2(fd, STDOUT_FILENO);
            close(fd);
        }
        execvp(c_args[0], c_args.data());
        perror(cmd.name.c_str());
        _exit(1);
    }
    else if (pid < 0)
    {
        perror("fork");
        return 1;
    }
    else
    {
        if (cmd.background)
        {
            std::cout << "[started] pid " << pid << std::endl;
            return 0;
        }
        int status;
        waitpid(pid, &status, 0);
        if (WIFEXITED(status))
        {
            return WEXITSTATUS(status);
        }
        else
        {
            return 1;
        }
    }
}