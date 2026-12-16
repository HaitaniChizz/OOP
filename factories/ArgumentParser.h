#ifndef ARGUMENTPARSER_H
#define ARGUMENTPARSER_H

#include <string>
#include <stdexcept>
#include <cstdint>
#include <cstddef>

#include "../exceptions/Exceptions.h"

namespace ArgumentParser
{
    inline int64_t parseInteger(const std::string& value){
        std::size_t position = 0;
        int64_t result;

        try {
            result = std::stoll(value, &position);
        } catch (const std::invalid_argument&){
            throw ConfigException("Invalid integer argument: " + value);
        } catch (const std::out_of_range&){
            throw ConfigException("Integer argument is too large or too small: " + value);
        }

        if (position != value.size()){
            throw ConfigException("Invalid integer argument: " + value);
        }

        return result;
    }
}

#endif