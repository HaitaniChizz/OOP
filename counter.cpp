#include "counter.h"
#include "utils.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>

WordFreq WordCounter::countWords(const std::string& inputPath) const
{
    std::ifstream file(inputPath);
    WordFreq freq;
    std::string line;

    while (std::getline(file, line))
    {
        std::string word;

        for (char c : line)
        {
            if (TextUtils::isWordChar(c))
            {
                word += TextUtils::toLower(std::string(1, c));
            }
            else if (!word.empty())
            {
                ++freq[word];
                word.clear();
            }
        }

        if (!word.empty())
        {
            ++freq[word];
        }
    }

    return freq;
}

std::size_t WordCounter::totalOccurrences(const WordFreq& freq) const
{
    std::size_t total = 0;

    for (const auto& p : freq)
    {
        total += p.second;
    }

    return total;
}

void CsvWriter::writeCsv(const WordFreq& freq, std::size_t totalWords, const std::string& outputPath) const
{
    std::ofstream file(outputPath);

    std::vector<std::pair<std::string, std::size_t>> sorted(freq.begin(), freq.end());

    std::sort(sorted.begin(), sorted.end(), [](const auto& a, const auto& b)
        {
            if (a.second != b.second)
            {
                return a.second > b.second;
            }

            return a.first < b.first;
        });

    file << "Word;Frequency;Frequency(%)\n";
    file << std::fixed << std::setprecision(2);

    for (const auto& p : sorted)
    {
        const double percent = totalWords == 0 ? 0.0 : 100.0 * static_cast<double>(p.second) / static_cast<double>(totalWords);

        file << p.first << ';' << p.second << ';' << percent << '\n';
    }
}
