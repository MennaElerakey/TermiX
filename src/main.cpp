#include "parser.h"
#include "executor.h"
#include "builtins.h"
#include <iostream>
#include <string>
using namespace std;
int main()
{
    cout << "Welcome to TermiX!" << endl;
    string command;
    while (true)
    {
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