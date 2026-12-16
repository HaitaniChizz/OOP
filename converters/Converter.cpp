#include "Converter.h"

#include <utility>
#include <stdexcept>

#include "../exceptions/Exceptions.h"

Converter::Converter(std::unique_ptr<SampleStream> input) : input_(std::move(input)){
    if (!input_){
        throw ConverterException("Invalid input stream");
    }
}

uint64_t Converter::getSampleCount() const {
    return input_->getSampleCount();
}