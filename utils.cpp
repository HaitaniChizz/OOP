#include "utils.h"

#include <cctype>

std::string TextUtils::toLower(const std::string& s)
{
    std::string result = s;

    for (char& c : result)
    {
        c = static_cast<char>(
            std::tolower(static_cast<unsigned char>(c)));
    }

    return result;
}

bool TextUtils::isWordChar(char c)
{
    return std::isalnum(static_cast<unsigned char>(c)) != 0;
}

