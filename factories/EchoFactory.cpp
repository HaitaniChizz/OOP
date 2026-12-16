#include "EchoFactory.h"
#include "ArgumentParser.h"
#include "../converters/EchoConverter.h"
#include "../exceptions/Exceptions.h"

#include <stdexcept>
#include <utility>

std::unique_ptr<Converter> EchoFactory::create(std::unique_ptr<SampleStream> input, const std::vector<std::string>& args, const std::vector<std::string>&) const {

    if (args.size() != 2){
        throw ConfigException("Echo requires exactly two arguments");
    }

    int64_t delayMilliseconds = ArgumentParser::parseInteger(args[0]);

    int64_t echoPercent = ArgumentParser::parseInteger(args[1]);

    return std::make_unique<EchoConverter>(std::move(input), delayMilliseconds, echoPercent);
}

std::string EchoFactory::getName() const {
    return "echo";
}

std::string EchoFactory::getDescription() const {
    return "echo <delay_ms> <percent> - Adds echo with the specified delay (1-10000 ms) and volume (0-100%)";
}