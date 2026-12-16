#include "WavReader.h"

#include <cstring>
#include <stdexcept>

#include "../exceptions/Exceptions.h"

WavReader::WavReader(const std::string& path)
    : sampleCount_(0), currentSample_(0){
    file_.open(path, std::ios::binary);

    if (!file_.is_open()){
        throw WavReadException("Cannot open WAV file: " + path);
    }

    char riff[4];
    char wave[4];

    file_.read(riff, 4);
    file_.seekg(4, std::ios::cur);
    file_.read(wave, 4);

    if (!file_ || std::memcmp(riff, "RIFF", 4) != 0 || std::memcmp(wave, "WAVE", 4) != 0){
        throw WavReadException("Invalid WAV header");
    }

    bool fmtFound = false;

    while (true){
        char chunkId[4];
        uint32_t chunkSize;

        file_.read(chunkId, 4);
        file_.read(reinterpret_cast<char*>(&chunkSize), sizeof(chunkSize));

        if (!file_){
            throw WavReadException("Cannot read WAV chunk");
        }

        if (std::memcmp(chunkId, "fmt ", 4) == 0){
            if (chunkSize < 16){
                throw WavReadException("Invalid fmt chunk size");
            }

            uint16_t audioFormat;
            uint16_t numChannels;
            uint32_t sampleRate;
            uint32_t byteRate;
            uint16_t blockAlign;
            uint16_t bitsPerSample;

            file_.read(reinterpret_cast<char*>(&audioFormat), sizeof(audioFormat));
            file_.read(reinterpret_cast<char*>(&numChannels), sizeof(numChannels));
            file_.read(reinterpret_cast<char*>(&sampleRate), sizeof(sampleRate));
            file_.read(reinterpret_cast<char*>(&byteRate), sizeof(byteRate));
            file_.read(reinterpret_cast<char*>(&blockAlign), sizeof(blockAlign));
            file_.read(reinterpret_cast<char*>(&bitsPerSample), sizeof(bitsPerSample));

            if (!file_){
                throw WavReadException("Cannot read WAV format");
            }

            if (audioFormat != 1 || numChannels != 1 || sampleRate != 44100 || byteRate != 88200 || blockAlign != 2 || bitsPerSample != 16){
                throw WavReadException("Unsupported WAV format");
            }

            file_.seekg(chunkSize - 16, std::ios::cur);

            fmtFound = true;

        } else if (std::memcmp(chunkId, "data", 4) == 0){
            if (!fmtFound){
                throw WavReadException("Data chunk found before fmt chunk");
            }

            if (chunkSize % 2 != 0){
                throw WavReadException("Invalid data chunk size");
            }

            sampleCount_ = chunkSize / 2;

            break;

        } else {
            file_.seekg(chunkSize, std::ios::cur);
        }

        if (chunkSize % 2 != 0){
            file_.seekg(1, std::ios::cur);
        }

        if (!file_){
            throw WavReadException("Cannot skip WAV chunk");
        }
    }
}

bool WavReader::readSample(int16_t& sample){
    if (currentSample_ >= sampleCount_){
        return false;
    }

    file_.read(reinterpret_cast<char*>(&sample), sizeof(sample));

    if (!file_){
        throw WavReadException("Cannot read WAV sample");
    }

    ++currentSample_;

    return true;
}

uint64_t WavReader::getSampleCount() const {
    return sampleCount_;
}