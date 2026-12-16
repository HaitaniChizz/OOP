#include "MuteConverter.h"

#include <stdexcept>
#include <utility>

#include "../exceptions/Exceptions.h"

MuteConverter::MuteConverter(std::unique_ptr<SampleStream> input, int64_t startSeconds, int64_t endSeconds)
    : Converter(std::move(input)){
        if (startSeconds < 0){
            throw ConverterException("Mute start time cannot be negative");
        }

        if (endSeconds < startSeconds){
            throw ConverterException("Mute end time cannot be earlier than start time");
        }

        if (static_cast<uint64_t>(endSeconds) > UINT64_MAX / 44100){
            throw ConverterException("Mute interval is too large");
        }

        startSample_ = static_cast<uint64_t>(startSeconds) * 44100;
        endSample_ = static_cast<uint64_t>(endSeconds) * 44100;
}

bool MuteConverter::readSample(int16_t& sample){
    if (!input_->readSample(sample)){
        return false;
    }

    if (currentSample_ >= startSample_ && currentSample_ < endSample_){
        sample = 0;
    }

    ++currentSample_;

    return true;
}