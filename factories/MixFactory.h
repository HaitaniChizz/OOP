#ifndef MIXFACTORY_H
#define MIXFACTORY_H

#include "ConverterFactory.h"

class MixFactory : public ConverterFactory
{
public:
    std::unique_ptr<Converter> create(std::unique_ptr<SampleStream> input, const std::vector<std::string>& args, const std::vector<std::string>& inputFiles) const override;

    std::string getName() const override;

    std::string getDescription() const override;
};

#endif