#ifndef ECHOCONVERTER_H
#define ECHOCONVERTER_H

#include <memory>
#include <vector>
#include <cstddef>

#include "Converter.h"

class EchoConverter : public Converter
{
private:
    std::vector<int16_t> buffer_;
    std::size_t position_ = 0;
    int64_t echoPercent_;

public:
    EchoConverter(std::unique_ptr<SampleStream> input, int64_t delayMilliseconds, int64_t echoPercent);

    bool readSample(int16_t& sample) override;
};

#endif