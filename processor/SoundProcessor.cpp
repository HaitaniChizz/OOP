#include "SoundProcessor.h"

#include "../wav/WavReader.h"
#include "../wav/WavWriter.h"
#include "../exceptions/Exceptions.h"

#include <memory>
#include <utility>
#include <stdexcept>
#include <filesystem>

void SoundProcessor::process(const std::string& configPath, const std::string& outputPath, const std::vector<std::string>& inputFiles) const {
    if (inputFiles.empty()){
        throw ArgumentException("At least one input file is required");
    }

    if (std::filesystem::exists(outputPath)){
        for (const auto& inputPath : inputFiles){
            if (std::filesystem::equivalent(outputPath, inputPath)){
                throw ArgumentException("Output file must not be an input file");
            }
        }

        if (std::filesystem::equivalent(outputPath, configPath)){
            throw ArgumentException("Output file must not be the config file");
        }
    }

    auto commands = parser_.parse(configPath);

    std::unique_ptr<SampleStream> stream = std::make_unique<WavReader>(inputFiles[0]);

    for (const auto& command : commands){
        try {
            const ConverterFactory& factory = registry_.getFactory(command.name);

            stream = factory.create(std::move(stream), command.args, inputFiles);

        } catch (const SoundException& error){
            throw SoundException("Config line " + std::to_string(command.lineNumber) + ": " + error.what(), error.getExitCode());
        }
    }

    WavWriter writer(outputPath, stream->getSampleCount());

    int16_t sample;

    while (stream->readSample(sample)){
        writer.writeSample(sample);
    }

    writer.finish();
}

void SoundProcessor::printHelp(std::ostream& output) const {
    output << "Usage:\n";
    output << "  sound_processor -h\n";
    output << "  sound_processor -c config.txt output.wav input1.wav [input2.wav ...]\n";

    output << "\nAvailable converters:\n";

    registry_.printHelp(output);
}