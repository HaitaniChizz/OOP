#ifndef WAVWRITER_H
#define WAVWRITER_H

#include <cstdint>
#include <fstream>
#include <string>

class WavWriter
{
private:
    std::ofstream file_;
    uint64_t sampleCount_ = 0;
    uint64_t currentSample_ = 0;

    void writeHeader();

public:
    explicit WavWriter(const std::string& path, uint64_t sampleCount);

    void writeSample(int16_t sample);
    void finish();
};

#endif