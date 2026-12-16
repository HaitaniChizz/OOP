#ifndef MIXCONVERTER_H
#define MIXCONVERTER_H

#include <memory>

#include "Converter.h"

class MixConverter : public Converter
{
private:
    std::unique_ptr<SampleStream> additional_;
    uint64_t startSample_;
    uint64_t currentSample_ = 0;
    bool additionalFinished_ = false;

public:
    MixConverter(std::unique_ptr<SampleStream> input, std::unique_ptr<SampleStream> additional, int64_t startSeconds = 0);

    bool readSample(int16_t& sample) override;
};

#endif