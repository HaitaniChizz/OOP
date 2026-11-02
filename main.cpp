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
    counter.countWords(inputPath);

    CsvWriter writer(outputPath);
    writer.writeCsv(counter.getFrequencies(),counter.getTotal());

    std::cout << "Done. Unique words: " << counter.getFrequencies().size() << ", total occurrences: " << counter.getTotal() << '\n';

    return 0;
}

