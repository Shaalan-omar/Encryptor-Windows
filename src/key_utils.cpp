// src/key_utils.cpp
#include "key_utils.h"
#include "quote_utils.h" // because it needs quote_to_morse_binary()

std::array<uint8_t, 32> derive_aes_key(const std::string& quote) {
    std::vector<uint8_t> morse_binary = quote_to_morse_binary(quote);
    std::array<uint8_t, 32> aes_key;
    crypto_hash_sha256(aes_key.data(), morse_binary.data(), morse_binary.size());
    return aes_key;
}
