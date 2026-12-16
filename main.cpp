#include <iostream>
#include <string>
#include <vector>
#include <exception>

#include "processor/SoundProcessor.h"
#include "exceptions/Exceptions.h"

int main(int argc, char* argv[]){
    try {
        SoundProcessor processor;

        if (argc == 2 && std::string(argv[1]) == "-h"){
            processor.printHelp(std::cout);
            return 0;
        }

        if (argc < 5 || std::string(argv[1]) != "-c"){
            throw ArgumentException("Invalid command line arguments. Use -h for help");
        }

        std::string configPath = argv[2];
        std::string outputPath = argv[3];

        std::vector<std::string> inputFiles;

        for (int i = 4; i < argc; ++i){
            inputFiles.push_back(argv[i]);
        }

        processor.process(configPath, outputPath, inputFiles);

        return 0;

    } catch (const SoundException& error){
        std::cerr << error.what() << '\n';
        return error.getExitCode();

    } catch (const std::exception& error){
        std::cerr << error.what() << '\n';
        return 6;

    } catch (...){
        std::cerr << "Unknown error\n";
        return 6;
    }
}