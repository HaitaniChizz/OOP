#include "counter.h"

#include <iostream>

int main(int argc, char** argv)
{
    if (argc != 3)
    {
        std::cerr << "Incorrect number of arguments\n";
        return 1;
    }

    const std::string inputPath  = argv[1];
    const std::string outputPath = argv[2];

    WordFreq freq = countWords(inputPath);
    const std::size_t total = totalOccurrences(freq);

    writeCsv(freq, total, outputPath);

    std::cout << "Done. Unique words: " << freq.size() << ", total occurrences: " << total << "\n";

}
