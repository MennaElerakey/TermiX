#include "parser.h"
#include <cctype>
#include <cstdlib>
#include <sstream>
using namespace std;

// Replaces $NAME and ${NAME} with the value of the environment variable.
// An unknown variable becomes an empty string. A lone '$' stays as it is.
static string expandVariables(const string &text)
{
    string result;
    size_t i = 0;
    while (i < text.size())
    {
        if (text[i] != '$' || i + 1 >= text.size())
        {
            result += text[i++];
            continue;
        }
        string name;
        size_t next = i + 1;
        if (text[next] == '{')
        {
            size_t close = text.find('}', next);
            if (close == string::npos)
            {
                result += text[i++];
                continue;
            }
            name = text.substr(next + 1, close - next - 1);
            next = close + 1;
        }
        else if (isalpha(static_cast<unsigned char>(text[next])) || text[next] == '_')
        {
            while (next < text.size() && (isalnum(static_cast<unsigned char>(text[next])) || text[next] == '_'))
            {
                name += text[next++];
            }
        }
        else
        {
            result += text[i++];
            continue;
        }
        const char *value = getenv(name.c_str());
        if (value)
        {
            result += value;
        }
        i = next;
    }
    return result;
}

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

    // Variables are expanded last, so a value can never be mistaken for <, > or &.
    cmd.name = expandVariables(cmd.name);
    for (size_t i = 0; i < cmd.arguments.size(); ++i)
    {
        cmd.arguments[i] = expandVariables(cmd.arguments[i]);
    }
    cmd.inputFile = expandVariables(cmd.inputFile);
    cmd.outputFile = expandVariables(cmd.outputFile);
    return cmd;
}