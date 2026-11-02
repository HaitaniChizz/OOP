#include "counter.h"
#include "utils.h"

#include <fstream>
#include <iomanip>
#include <list>
#include <string>
#include <utility>

void WordCounter::countWords(const std::string& inputPath)
{
    freq.clear();
    total = 0;

    std::ifstream file(inputPath);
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
                ++total;
                word.clear();
            }
        }

        if (!word.empty())
        {
            ++freq[word];
            ++total;
        }
    }
}

std::size_t WordCounter::getTotal() const
{
    return total;
}

const WordFreq& WordCounter::getFrequencies() const
{
    return freq;
}

CsvWriter::CsvWriter(const std::string& path)
    : outputPath(path)
{
}

void CsvWriter::writeCsv(const WordFreq& freq, std::size_t totalWords) const
{
    std::ofstream file(outputPath);

    std::list<std::pair<std::string, std::size_t>> sorted(freq.begin(), freq.end());

    sorted.sort([](const auto& a, const auto& b)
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

