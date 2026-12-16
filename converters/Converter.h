#ifndef CONVERTER_H
#define CONVERTER_H

#include <memory>

#include "../streams/SampleStream.h"

class Converter : public SampleStream
{
protected:
    std::unique_ptr<SampleStream> input_;

public:
    explicit Converter(std::unique_ptr<SampleStream> input);
    
    uint64_t getSampleCount() const override;
};

#endif