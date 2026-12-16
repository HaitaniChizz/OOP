#ifndef MUTECONVERTER_H
#define MUTECONVERTER_H

#include <memory>

#include "Converter.h"

class MuteConverter : public Converter
{
private:
    uint64_t startSample_;
    uint64_t endSample_;
    uint64_t currentSample_ = 0;

public:
    MuteConverter(std::unique_ptr<SampleStream> input, int64_t startSeconds, int64_t endSeconds);

    bool readSample(int16_t& sample) override;
};

#endif