#include "parser.h"
#include "executor.h"
#include "builtins.h"
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <sys/wait.h>
using namespace std;
int main()
{
    cout << "Welcome to TermiX!" << endl;
    string command;
    while (true)
    {
        while (waitpid(-1, nullptr, WNOHANG) > 0)
        {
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