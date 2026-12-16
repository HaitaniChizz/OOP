#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>

class SoundException : public std::runtime_error
{
private:
    int exitCode_;

public:
    SoundException(const std::string& message, int exitCode)
        : std::runtime_error(message), exitCode_(exitCode){}

    int getExitCode() const noexcept {
        return exitCode_;
    }
};


class ArgumentException : public SoundException
{
public:
    explicit ArgumentException(const std::string& message)
        : SoundException(message, 1){}
};


class ConfigException : public SoundException
{
public:
    explicit ConfigException(const std::string& message)
        : SoundException(message, 2){}
};


class WavReadException : public SoundException
{
public:
    explicit WavReadException(const std::string& message)
        : SoundException(message, 3){}
};


class WavWriteException : public SoundException
{
public:
    explicit WavWriteException(const std::string& message)
        : SoundException(message, 4){}
};


class ConverterException : public SoundException
{
public:
    explicit ConverterException(const std::string& message)
        : SoundException(message, 5){}
};

#endif