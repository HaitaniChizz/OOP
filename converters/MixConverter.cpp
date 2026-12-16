#include "MixConverter.h"

#include <stdexcept>
#include <utility>

#include "../exceptions/Exceptions.h"

MixConverter::MixConverter(std::unique_ptr<SampleStream> input, std::unique_ptr<SampleStream> additional, int64_t startSeconds)
    : Converter(std::move(input)),
      additional_(std::move(additional)){
        if (!additional_){
            throw ConverterException("Mix requires a valid additional stream");
        }

        if (startSeconds < 0){
            throw ConverterException("Mix start time cannot be negative");
        }

        if (static_cast<uint64_t>(startSeconds) > UINT64_MAX / 44100){
            throw ConverterException("Mix start time is too large");
        }

        startSample_ = static_cast<uint64_t>(startSeconds) * 44100;
}

bool MixConverter::readSample(int16_t& sample){
    if (!input_->readSample(sample)){
        return false;
    }

    if (currentSample_ >= startSample_ && !additionalFinished_){
        int16_t additionalSample;

        if (additional_->readSample(additionalSample)){
            sample = static_cast<int16_t>((static_cast<int32_t>(sample) + additionalSample) / 2);
        } else {
            additionalFinished_ = true;
        }
    }

    ++currentSample_;
    return true;
}