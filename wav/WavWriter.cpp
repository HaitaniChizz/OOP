#include "WavWriter.h"

#include <stdexcept>

#include "../exceptions/Exceptions.h"

WavWriter::WavWriter(const std::string& path, uint64_t sampleCount)
    : sampleCount_(sampleCount), currentSample_(0){
    if (sampleCount_ > (UINT32_MAX - 36) / 2){
        throw WavWriteException("WAV file is too large");
    }

    file_.open(path, std::ios::binary);

    if (!file_.is_open()){
        throw WavWriteException("Cannot open output WAV file: " + path);
    }

    uint32_t dataSize = static_cast<uint32_t>(sampleCount_ * 2);
    uint32_t riffSize = 36 + dataSize;
    uint32_t fmtSize = 16;

    uint16_t audioFormat = 1;
    uint16_t numChannels = 1;
    uint32_t sampleRate = 44100;
    uint32_t byteRate = 88200;
    uint16_t blockAlign = 2;
    uint16_t bitsPerSample = 16;

    file_.write("RIFF", 4);
    file_.write(reinterpret_cast<const char*>(&riffSize), sizeof(riffSize));
    file_.write("WAVE", 4);

    file_.write("fmt ", 4);
    file_.write(reinterpret_cast<const char*>(&fmtSize), sizeof(fmtSize));
    file_.write(reinterpret_cast<const char*>(&audioFormat), sizeof(audioFormat));
    file_.write(reinterpret_cast<const char*>(&numChannels), sizeof(numChannels));
    file_.write(reinterpret_cast<const char*>(&sampleRate), sizeof(sampleRate));
    file_.write(reinterpret_cast<const char*>(&byteRate), sizeof(byteRate));
    file_.write(reinterpret_cast<const char*>(&blockAlign), sizeof(blockAlign));
    file_.write(reinterpret_cast<const char*>(&bitsPerSample), sizeof(bitsPerSample));

    file_.write("data", 4);
    file_.write(reinterpret_cast<const char*>(&dataSize), sizeof(dataSize));

    if (!file_){
        throw WavWriteException("Cannot write WAV header");
    }
}

void WavWriter::writeSample(int16_t sample){
    if (currentSample_ >= sampleCount_){
        throw WavWriteException("Too many WAV samples");
    }

    file_.write(reinterpret_cast<const char*>(&sample), sizeof(sample));

    if (!file_){
        throw WavWriteException("Cannot write WAV sample");
    }

    ++currentSample_;
}

void WavWriter::finish(){
    if (currentSample_ != sampleCount_){
        throw WavWriteException("Incorrect number of written samples");
    }

    file_.close();

    if (!file_){
        throw WavWriteException("Cannot close output WAV file");
    }
}