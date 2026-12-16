#include "ConfigParser.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>

#include "../exceptions/Exceptions.h"

std::vector<ConfigCommand> ConfigParser::parse(const std::string& path) const {
    std::ifstream file(path);

    if (!file.is_open()){
        throw ConfigException("Cannot open config file: " + path);
    }

    std::vector<ConfigCommand> commands;

    std::string line;
    std::size_t lineNumber = 0;

    while (std::getline(file, line)){
        ++lineNumber;

        std::istringstream stream(line);

        ConfigCommand command;

        if (!(stream >> command.name)){
            continue;
        }

        if (command.name[0] == '#'){
            continue;
        }

        command.lineNumber = lineNumber;

        std::string arg;

        while (stream >> arg){
            command.args.push_back(arg);
        }

        commands.push_back(std::move(command));
    }

    if (file.bad() || !file.eof()){
        throw ConfigException("Error reading config file: " + path);
    }

    return commands;
}