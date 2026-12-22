#include "parser.h"
#include "executor.h"
#include "builtins.h"
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <csignal>
#include <sys/wait.h>
using namespace std;

volatile sig_atomic_t childFinished = 0;

void onSigchld(int)
{
    childFinished = 1;
}
int main()
{
    signal(SIGINT, SIG_IGN);
    signal(SIGCHLD, onSigchld);
    cout << "Welcome to TermiX!" << endl;
    string command;
    while (true)
    {
        if (childFinished)
        {
            childFinished = 0;
            pid_t done;
            while ((done = waitpid(-1, nullptr, WNOHANG)) > 0)
            {
                cout << "[finished] pid " << done << endl;
            }
        }
        cout << "TermiX> ";
        getline(cin, command);
        if (!cin)
        {
            cout << endl;
            break;
        }

        // Split the line at '|' and parse each part as its own command.
        vector<Command> cmds;
        istringstream lineStream(command);
        string part;
        while (getline(lineStream, part, '|'))
        {
            cmds.push_back(parseCommand(part));
        }
        size_t last = command.find_last_not_of(" \t");
        if (last != string::npos && command[last] == '|')
        {
            cmds.push_back(Command());
        }

        if (cmds.empty() || (cmds.size() == 1 && cmds[0].name.empty()))
        {
            continue;
        }
        bool bad = false;
        for (size_t i = 0; i < cmds.size(); ++i)
        {
            if (cmds[i].name.empty())
            {
                bad = true;
            }
        }
        if (bad)
        {
            cout << "TermiX: syntax error near '|'" << endl;
            continue;
        }

        if (cmds.size() == 1)
        {
            Command &cmd = cmds[0];
            if (cmd.name == "exit")
            {
                break;
            }
            if (isBuiltin(cmd))
            {
                runBuiltin(cmd);
                continue;
            }
            executeCommand(cmd);
        }
        else
        {
            executePipeline(cmds);
        }
    }
    cout << "TermiX Stopped!" << endl;
}