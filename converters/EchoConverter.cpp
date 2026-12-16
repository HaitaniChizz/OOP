#include "EchoConverter.h"

#include <stdexcept>
#include <utility>
#include <algorithm>

#include "../exceptions/Exceptions.h"

EchoConverter::EchoConverter(std::unique_ptr<SampleStream> input, int64_t delayMilliseconds, int64_t echoPercent) : Converter(std::move(input)),
      echoPercent_(echoPercent){

    if (delayMilliseconds <= 0 || delayMilliseconds > 10000){
        throw ConverterException("Echo delay must be between 1 and 10000 milliseconds");
    }

    if (echoPercent < 0 || echoPercent > 100){
        throw ConverterException("Echo volume must be between 0 and 100 percent");
    }

    std::size_t delaySamples = static_cast<std::size_t>(
        delayMilliseconds * 44100 / 1000
    );

    buffer_.resize(delaySamples, 0);
}

bool EchoConverter::readSample(int16_t& sample){
    if (!input_->readSample(sample)){
        return false;
    }

    int16_t delayedSample = buffer_[position_];

    buffer_[position_] = sample;

    int32_t result = static_cast<int32_t>(sample) +
        static_cast<int32_t>(delayedSample * echoPercent_ / 100);

    result = std::clamp(result, int32_t(-32768), int32_t(32767));

    sample = static_cast<int16_t>(result);

    position_ = (position_ + 1) % buffer_.size();

    return true;
}