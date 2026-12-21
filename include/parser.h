#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>

struct Command
{
    std::string name;
    std::vector<std::string> arguments;
    std::string inputFile;
    std::string outputFile;
    bool background = false;
};

Command parseCommand(const std::string &line);

#endif