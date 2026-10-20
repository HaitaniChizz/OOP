#include "counter.h"
#include "utils.h"

#include <fstream>
#include <list>
#include <vector>
#include <algorithm>
#include <iomanip>

WordFreq countWords(const std::string& inputPath)
{
    std::ifstream in(inputPath);

    std::list<std::string> lines; // обрабатывать строку сразу
    std::string line;
    while (std::getline(in, line))
        lines.push_back(line);
    in.close();

    WordFreq freq;

    for (const std::string& ln : lines)
    {
        std::string word;
        for (char c : ln)
        {
            if (isWordChar(c))
            {
                word.push_back(c);
            }
            else if (!word.empty())
            {
                ++freq[toLower(word)];
                word.clear();
            }
        }

        if (!word.empty())
            ++freq[toLower(word)];
    }

    return freq;
}

std::size_t totalOccurrences(const WordFreq& freq)
{
    std::size_t total = 0;
    for (const auto& kv : freq)
        total += kv.second;
    return total;
}

void writeCsv(const WordFreq& freq, std::size_t totalWords, const std::string& outputPath)
{
    if (totalWords == 0)
        throw std::runtime_error("No words found in input file.");

    std::vector<std::pair<std::string, std::size_t>> items(freq.begin(), freq.end());

    std::sort(items.begin(), items.end(), [](const auto& a, const auto& b)
        {
            if (a.second != b.second)
                return a.second > b.second;  
            return a.first < b.first;        
        });

    std::ofstream out(outputPath);

    out << "Word;Frequency;Frequency(%)\n";
    out << std::fixed << std::setprecision(2);

    for (const auto& p : items)
    {
        const double percent = 100.0 * static_cast<double>(p.second) / static_cast<double>(totalWords);

        out << p.first << ';' << p.second << ';' << percent << '\n';
    }
    out.close();
}