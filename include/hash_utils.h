#pragma once

#include <vector>
#include <cstdint>
#include <array>

// Computes SHA-256 of the input data and returns a 32-byte key
std::array<uint8_t, 32> sha256(const std::vector<uint8_t>& data);
