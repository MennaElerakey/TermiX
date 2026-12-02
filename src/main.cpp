#include "parser.h"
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
        cout << "Command: " << cmd.name << endl;
        for (size_t i = 0; i < cmd.arguments.size(); ++i)
        {
            cout << "Arg " << i + 1 << ": " << cmd.arguments[i] << endl;
        }
    }
    cout << "TermiX Stopped!" << endl;
}