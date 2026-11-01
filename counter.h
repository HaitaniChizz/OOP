#ifndef COUNTER_H
#define COUNTER_H
#include <cstddef>
#include <map>
#include <string>

using WordFreq = std::map<std::string, std::size_t>;

class WordCounter
{
public:
    WordFreq countWords(const std::string& inputPath) const;
    std::size_t totalOccurrences(const WordFreq& freq) const;
};

class CsvWriter
{
public:
    void writeCsv(const WordFreq& freq, std::size_t totalWords, const std::string& outputPath) const;
};

#endif

