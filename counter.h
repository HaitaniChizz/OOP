#ifndef COUNTER_H
#define COUNTER_H

#include <cstddef>
#include <map>
#include <string>

using WordFreq = std::map<std::string, std::size_t>;

class WordCounter
{
private:
    WordFreq freq;
    std::size_t total = 0;

public:
    void countWords(const std::string& inputPath);
    std::size_t getTotal() const;
    const WordFreq& getFrequencies() const;
};

class CsvWriter
{
    
private:
    std::string outputPath;

public:
    explicit CsvWriter(const std::string& path);
    void writeCsv(const WordFreq& freq, std::size_t totalWords) const;
};

#endif

