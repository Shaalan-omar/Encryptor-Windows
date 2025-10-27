#include "quote_utils.h"
#include <cctype>

std::unordered_map<char, std::string> MORSE_TABLE = {
    {'A', ".-"},    {'B', "-..."},  {'C', "-.-."}, {'D', "-.."},   {'E', "."},
    {'F', "..-."},  {'G', "--."},   {'H', "...."}, {'I', ".."},    {'J', ".---"},
    {'K', "-.-"},   {'L', ".-.."},  {'M', "--"},   {'N', "-."},    {'O', "---"},
    {'P', ".--."},  {'Q', "--.-"},  {'R', ".-."},  {'S', "..."},   {'T', "-"},
    {'U', "..-"},   {'V', "...-"},  {'W', ".--"},  {'X', "-..-"},  {'Y', "-.--"},
    {'Z', "--.."},
    {'0', "-----"}, {'1', ".----"}, {'2', "..---"},{'3', "...--"}, {'4', "....-"},
    {'5', "....."}, {'6', "-...."}, {'7', "--..."},{'8', "---.."}, {'9', "----."},
    {' ', "/"}
};

std::vector<uint8_t> quote_to_morse_binary(const std::string& quote) {
    std::vector<uint8_t> binary;

    for (char c : quote) {
        c = std::toupper(c);
        if (MORSE_TABLE.count(c)) {
            const std::string& morse = MORSE_TABLE[c];
            for (char symbol : morse) {
                if (symbol == '.') {
                    binary.push_back(0);
                } else if (symbol == '-') {
                    binary.push_back(1);
                } else if (symbol == '/') {
                    binary.push_back(2);
                }
            }
            binary.push_back(2); // separator between letters
        }
    }

    return binary;
}
