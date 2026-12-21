#include "parser.h"
#include "executor.h"
#include "builtins.h"
#include <iostream>
#include <string>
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
        Command cmd = parseCommand(command);

        if (cmd.name.empty())
        {
            continue;
        }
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
    cout << "TermiX Stopped!" << endl;
}