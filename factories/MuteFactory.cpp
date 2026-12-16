#include "MuteFactory.h"
#include "ArgumentParser.h"
#include "../converters/MuteConverter.h"
#include "../exceptions/Exceptions.h"

#include <stdexcept>
#include <utility>

std::unique_ptr<Converter> MuteFactory::create(std::unique_ptr<SampleStream> input, const std::vector<std::string>& args, const std::vector<std::string>&) const {

    if (args.size() != 2){
        throw ConfigException("Mute requires exactly two arguments");
    }

    int64_t startSeconds = ArgumentParser::parseInteger(args[0]);

    int64_t endSeconds = ArgumentParser::parseInteger(args[1]);

    return std::make_unique<MuteConverter>(std::move(input), startSeconds, endSeconds);
}

std::string MuteFactory::getName() const {
    return "mute";
}

std::string MuteFactory::getDescription() const {
    return "mute <start> <end> - Mutes audio in the specified interval (seconds)";
}