#include "FactoryRegistry.h"

#include "MuteFactory.h"
#include "MixFactory.h"
#include "EchoFactory.h"

#include "../exceptions/Exceptions.h"

#include <stdexcept>
#include <utility>

FactoryRegistry::FactoryRegistry(){
    registerFactory(std::make_unique<MuteFactory>());
    registerFactory(std::make_unique<MixFactory>());
    registerFactory(std::make_unique<EchoFactory>());
}

void FactoryRegistry::registerFactory(std::unique_ptr<ConverterFactory> factory){
    if (!factory){
        throw std::invalid_argument("Invalid factory");
    }

    std::string name = factory->getName();

    if (factories_.find(name) != factories_.end()){
        throw std::runtime_error("Factory already registered: " + name);
    }

    factories_.emplace(name, std::move(factory));
}

const ConverterFactory& FactoryRegistry::getFactory(const std::string& name) const {
    auto it = factories_.find(name);

    if (it == factories_.end()){
        throw ConfigException("Unknown converter: " + name);
    }

    return *it->second;
}

void FactoryRegistry::printHelp(std::ostream& output) const {
    for (const auto& element : factories_){
        output << element.second->getDescription() << '\n';
    }
}