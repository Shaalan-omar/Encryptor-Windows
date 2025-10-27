#pragma once

#include <vector>
#include <string>
#include <array>

// Encrypts a file and saves to filename.enc
bool encrypt_file(const std::string& input_path, const std::string& output_path, const std::array<uint8_t, 32>& key);

// Decrypts a .enc file and saves to original filename
bool decrypt_file(const std::string& input_path, const std::string& output_path, const std::array<uint8_t, 32>& key);
