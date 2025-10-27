// include/key_utils.h
#pragma once

#include <array>
#include <vector>
#include <string>
#include <sodium.h>

// Forward declaration of your Morse function
std::vector<uint8_t> quote_to_morse_binary(const std::string& quote);

// AES key derivation from quote
std::array<uint8_t, 32> derive_aes_key(const std::string& quote);
