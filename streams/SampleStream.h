#ifndef SAMPLESTREAM_H
#define SAMPLESTREAM_H

#include <cstdint>

class SampleStream
{
public:
    virtual ~SampleStream() = default;

    virtual bool readSample(int16_t& sample) = 0;
    virtual uint64_t getSampleCount() const = 0;
};

#endif