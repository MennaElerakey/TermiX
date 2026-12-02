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

  
    return cmd;
}
