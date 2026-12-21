#include "parser.h"
#include "executor.h"
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
using namespace std;
int main()
{
    // Stage one:
    cout << "Welcome to TermiX!" << endl;
    string command;
    while (true)
    {
        cout << "TermiX> ";
        getline(cin, command);
        if (command == "exit")
        {
            break;
        }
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
        executeCommand(cmd);
    }
    cout << "TermiX Stopped!" << endl;
}