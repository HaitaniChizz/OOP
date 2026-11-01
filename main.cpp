#include "counter.h"

#include <iostream>
#include <string>

int main(int argc, char** argv)
{
    if (argc != 3)
    {
        std::cout << "Incorrect number of arguements";
        return 1;
    }

    const std::string inputPath = argv[1];
    const std::string outputPath = argv[2];

    WordCounter counter;
    WordFreq freq = counter.countWords(inputPath);
    const std::size_t total = counter.totalOccurrences(freq);

    CsvWriter writer;
    writer.writeCsv(freq, total, outputPath);

    std::cout << "Done. Unique words: " << freq.size() << ", total occurrences: " << total << '\n';

    return 0;
}

