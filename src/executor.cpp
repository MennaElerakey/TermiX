#include "executor.h"
#include <fcntl.h>
#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdio>
#include <csignal>
// Runs inside a child process: sets up < and > redirection, then runs the program.
[[noreturn]] static void execChild(const Command &cmd)
{
    signal(SIGINT, cmd.background ? SIG_IGN : SIG_DFL);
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

    execvp(c_args[0], c_args.data());
    perror(cmd.name.c_str());
    _exit(1);
}

int executeCommand(const Command &cmd)
{
    pid_t pid = fork();
    if (pid == 0)
    {
        execChild(cmd);
    }
    else if (pid < 0)
    {
        perror("fork");
        return 1;
    }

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
    return 1;
}

int executePipeline(const std::vector<Command> &cmds)
{
    size_t n = cmds.size();
    if (n == 0)
    {
        return 0;
    }

    // One pipe between each pair of commands: n - 1 pipes, 2 file descriptors each.
    std::vector<int> fds(2 * (n - 1));
    for (size_t i = 0; i + 1 < n; ++i)
    {
        if (pipe(&fds[2 * i]) < 0)
        {
            perror("pipe");
            return 1;
        }
    }

    std::vector<pid_t> pids;
    for (size_t i = 0; i < n; ++i)
    {
        pid_t pid = fork();
        if (pid == 0)
        {
            if (i > 0)
            {
                dup2(fds[2 * (i - 1)], STDIN_FILENO);
            }
            if (i + 1 < n)
            {
                dup2(fds[2 * i + 1], STDOUT_FILENO);
            }
            for (size_t k = 0; k < fds.size(); ++k)
            {
                close(fds[k]);
            }
            execChild(cmds[i]);
        }
        if (pid < 0)
        {
            perror("fork");
        }
        else
        {
            pids.push_back(pid);
        }
    }

    for (size_t k = 0; k < fds.size(); ++k)
    {
        close(fds[k]);
    }
    if (pids.empty())
    {
        return 1;
    }
    if (cmds.back().background)
    {
        std::cout << "[started] pid " << pids.back() << std::endl;
        return 0;
    }

    int result = 1;
    for (size_t i = 0; i < pids.size(); ++i)
    {
        int status;
        waitpid(pids[i], &status, 0);
        if (i + 1 == pids.size() && WIFEXITED(status))
        {
            result = WEXITSTATUS(status);
        }
    }
    return result;
}