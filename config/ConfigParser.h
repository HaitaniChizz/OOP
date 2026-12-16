#ifndef CONFIGPARSER_H
#define CONFIGPARSER_H

#include <string>
#include <vector>
#include <cstddef>

struct ConfigCommand
{
    std::string name;
    std::vector<std::string> args;
    std::size_t lineNumber;
};

class ConfigParser
{
public:
    std::vector<ConfigCommand> parse(
        const std::string& path
    ) const;
};

#endif