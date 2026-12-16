#ifndef SOUNDPROCESSOR_H
#define SOUNDPROCESSOR_H

#include <string>
#include <vector>
#include <ostream>

#include "../factories/FactoryRegistry.h"
#include "../config/ConfigParser.h"

class SoundProcessor
{
private:
    FactoryRegistry registry_;
    ConfigParser parser_;

public:
    void process(const std::string& configPath, const std::string& outputPath, const std::vector<std::string>& inputFiles) const;

    void printHelp(std::ostream& output) const;
};

#endif