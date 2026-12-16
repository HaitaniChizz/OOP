#ifndef WAVREADER_H
#define WAVREADER_H

#include <cstdint>
#include <fstream>
#include <string>

#include "../streams/SampleStream.h"

class WavReader : public SampleStream
{
private:
    std::ifstream file_;
    uint64_t sampleCount_ = 0;
    uint64_t currentSample_ = 0;

    void readHeader();

public:
    explicit WavReader(const std::string& path);

    bool readSample(int16_t& sample) override;
    uint64_t getSampleCount() const override;
};

#endif