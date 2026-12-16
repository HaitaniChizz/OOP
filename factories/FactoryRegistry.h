#ifndef FACTORYREGISTRY_H
#define FACTORYREGISTRY_H

#include <map>
#include <memory>
#include <string>
#include <ostream>

#include "ConverterFactory.h"

class FactoryRegistry
{
private:
    std::map<std::string, std::unique_ptr<ConverterFactory>> factories_;

public:
    FactoryRegistry();

    void registerFactory(std::unique_ptr<ConverterFactory> factory);

    const ConverterFactory& getFactory(const std::string& name) const;

    void printHelp(std::ostream& output) const;
};

#endif