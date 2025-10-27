#pragma once

#include <string>
#include <unordered_map>
#include <vector>

extern std::unordered_map<char, std::string> MORSE_TABLE;

std::vector<uint8_t> quote_to_morse_binary(const std::string& quote);
