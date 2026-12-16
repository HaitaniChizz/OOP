#ifndef CONVERTERFACTORY_H
#define CONVERTERFACTORY_H

#include <memory>
#include <string>
#include <vector>

#include "../converters/Converter.h"

class ConverterFactory
{
public:
    virtual ~ConverterFactory() = default;

    virtual std::unique_ptr<Converter> create(std::unique_ptr<SampleStream> input, const std::vector<std::string>& args, const std::vector<std::string>& inputFiles) const = 0;

    virtual std::string getName() const = 0;

    virtual std::string getDescription() const = 0;
};

#endif