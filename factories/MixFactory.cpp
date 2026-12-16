#include "MixFactory.h"
#include "ArgumentParser.h"
#include "../converters/MixConverter.h"
#include "../wav/WavReader.h"
#include "../exceptions/Exceptions.h"

#include <stdexcept>
#include <utility>

std::unique_ptr<Converter> MixFactory::create(std::unique_ptr<SampleStream> input, const std::vector<std::string>& args, const std::vector<std::string>& inputFiles) const {

    if (args.size() != 1 && args.size() != 2){
        throw ConfigException("Mix requires one or two arguments");
    }

    if (args[0].size() < 2 || args[0][0] != '$'){
        throw ConfigException("Mix requires an input reference in the form $N");
    }

    std::string fileNumberString = args[0].substr(1);

    if (fileNumberString.find_first_not_of("0123456789") != std::string::npos){
        throw ConfigException("Invalid input file reference");
    }

    int64_t fileNumber =  ArgumentParser::parseInteger(fileNumberString);

    if (fileNumber <= 0 || static_cast<uint64_t>(fileNumber) > inputFiles.size()){
        throw ConfigException("Mix input file number is out of range");
    }

    int64_t startSeconds = 0;

    if (args.size() == 2){
        startSeconds = ArgumentParser::parseInteger(args[1]);
    }

    auto additional = std::make_unique<WavReader>(inputFiles[static_cast<std::size_t>(fileNumber - 1)]);

    return std::make_unique<MixConverter>(std::move(input), std::move(additional), startSeconds);
}

std::string MixFactory::getName() const {
    return "mix";
}

std::string MixFactory::getDescription() const {
    return "mix $N [start] - Mixes audio with input file N, starting at the specified time (seconds, default 0)";
}