#ifndef UTILS_H
#define UTILS_H

#include <string>

class TextUtils
{
public:
    static std::string toLower(const std::string& s);
    static bool isWordChar(char c);
};

#endif

