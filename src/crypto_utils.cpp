#include "crypto_utils.h"
#include <sodium.h>
#include <fstream>
#include <iostream>

bool encrypt_file(const std::string& input_path, const std::string& output_path, const std::array<uint8_t, 32>& key) {
    std::ifstream in(input_path, std::ios::binary);
    if (!in) {
        std::cerr << "[ERROR] Could not open file for encryption: " << input_path << "\n";
        return false;
    }

    std::vector<uint8_t> plaintext((std::istreambuf_iterator<char>(in)), {});
    in.close();

    std::vector<uint8_t> ciphertext(plaintext.size() + crypto_secretbox_MACBYTES);
    std::array<uint8_t, crypto_secretbox_NONCEBYTES> nonce;
    randombytes_buf(nonce.data(), nonce.size());

    crypto_secretbox_easy(ciphertext.data(), plaintext.data(), plaintext.size(), nonce.data(), key.data());

    std::ofstream out(output_path, std::ios::binary);
    if (!out) {
        std::cerr << "[ERROR] Could not write encrypted file: " << output_path << "\n";
        return false;
    }

    out.write(reinterpret_cast<const char*>(nonce.data()), nonce.size());
    out.write(reinterpret_cast<const char*>(ciphertext.data()), ciphertext.size());
    out.close();

    return true;
}

bool decrypt_file(const std::string& input_path, const std::string& output_path, const std::array<uint8_t, 32>& key) {
    std::ifstream in(input_path, std::ios::binary);
    if (!in) {
        std::cerr << "[ERROR] Could not open file for decryption: " << input_path << "\n";
        return false;
    }

    std::vector<uint8_t> file_data((std::istreambuf_iterator<char>(in)), {});
    in.close();

    if (file_data.size() < crypto_secretbox_NONCEBYTES + crypto_secretbox_MACBYTES) {
        std::cerr << "[ERROR] File too small to be valid encrypted content.\n";
        return false;
    }

    std::array<uint8_t, crypto_secretbox_NONCEBYTES> nonce;
    std::copy(file_data.begin(), file_data.begin() + nonce.size(), nonce.begin());

    std::vector<uint8_t> ciphertext(file_data.begin() + nonce.size(), file_data.end());
    std::vector<uint8_t> decrypted(ciphertext.size() - crypto_secretbox_MACBYTES);

    if (crypto_secretbox_open_easy(decrypted.data(), ciphertext.data(), ciphertext.size(), nonce.data(), key.data()) != 0) {
        std::cerr << "[ERROR] Decryption failed: Incorrect key or tampered data.\n";
        return false;
    }

    std::ofstream out(output_path, std::ios::binary);
    out.write(reinterpret_cast<const char*>(decrypted.data()), decrypted.size());
    out.close();

    return true;
}
