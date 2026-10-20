#ifndef COUNTER_H
#define COUNTER_H

#include <string>
#include <map>

using WordFreq = std::map<std::string, std::size_t>;

WordFreq countWords(const std::string& inputPath);

std::size_t totalOccurrences(const WordFreq& freq);

void writeCsv(const WordFreq& freq, std::size_t totalWords, const std::string& outputPath);

#endif 