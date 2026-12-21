#include "parser.h"
#include <sstream>
using namespace std;

Command parseCommand(const string &line)
{
    Command cmd;
    istringstream stream(line);
    stream >> cmd.name;
    string argument;
    while (stream >> argument)
    {
        cmd.arguments.push_back(argument);
    }
    if (!cmd.arguments.empty() && cmd.arguments.back() == "&")
    {
        cmd.background = true;
        cmd.arguments.pop_back();
    }
    for (size_t i = 0; i < cmd.arguments.size();)
    {
        if ((cmd.arguments[i] == "<" || cmd.arguments[i] == ">") && i + 1 < cmd.arguments.size())
        {
            if (cmd.arguments[i] == "<")
                cmd.inputFile = cmd.arguments[i + 1];
            else
                cmd.outputFile = cmd.arguments[i + 1];
            cmd.arguments.erase(cmd.arguments.begin() + i, cmd.arguments.begin() + i + 2);
        }
        else
        {
            ++i;
        }
    }
    return cmd;
}