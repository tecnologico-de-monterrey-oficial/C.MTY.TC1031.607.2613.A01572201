// Daniel Gómez Guerrero
// A01572201

#ifndef Normalize_h
#define Normalize_h

#include <string>
#include <cctype>
#include <algorithm>
#include <map>

using namespace std;

string normalize(const string& input) {
    // Mapa de char especiales en la lista
    static const map<string, string> specialCharMap = {
        {"á", "a"},
        {"Á", "a"},
        {"ö", "o"},
        {"Ö", "o"},
        {"é", "e"},
        {"É", "e"},
        {"í", "i"},
        {"Í", "i"},
        {"ó", "o"},
        {"Ó", "o"},
        {"ú", "u"},
        {"Ú", "u"},
        {"ñ", "n"},
        {"Ñ", "n"}
    };

    string result;
    result.reserve(input.size());

    size_t i = 0;
    while (i < input.size()) {
        unsigned char c = static_cast<unsigned char>(input[i]);

        // Determine byte length of the current UTF-8 character
        size_t charLen = 1;
        if ((c & 0xE0) == 0xC0 && i + 1 < input.size()) {
            charLen = 2;
        } else if ((c & 0xF0) == 0xE0 && i + 2 < input.size()) {
            charLen = 3;
        } else if ((c & 0xF8) == 0xF0 && i + 3 < input.size()) {
            charLen = 4;
        }

        string currentChar = input.substr(i, charLen);

        // 1. Check the map for special characters first
        auto it = specialCharMap.find(currentChar);
        if (it != specialCharMap.end()) {
            result += it->second;
        } else if (charLen == 1) {
            // 2. Lowercase standard ASCII characters
            result.push_back(static_cast<char>(tolower(c)));
        } else {
            // 3. Keep any unmapped multi-byte character as-is
            result += currentChar;
        }

        i += charLen;
    }

    return result;
}


#endif /* Normalize_h */