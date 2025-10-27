#include "gui_utils.h"
#include "key_utils.h"
#include "crypto_utils.h"

#include <iostream>
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

void gui_encrypt_path(const std::string& path, const std::string& quote, bool delete_originals, float& progress) {
    auto aes_key = derive_aes_key(quote);
    std::vector<fs::path> files;

    if (fs::is_regular_file(path)) {
        files.push_back(path);
    } else {
        for (auto& p : fs::recursive_directory_iterator(path)) {
            if (fs::is_regular_file(p))
                files.push_back(p.path());
        }
    }

    size_t total = files.size(), index = 0;
    for (const auto& file : files) {
        if (file.extension() == ".enc") continue;

        std::string input = file.string();
        std::string output = input + ".enc";

        encrypt_file(input, output, aes_key);
        if (delete_originals) fs::remove(input);

        progress = static_cast<float>(++index) / total;
    }
}

void gui_decrypt_path(const std::string& path, const std::string& quote, bool delete_originals, float& progress) {
    auto aes_key = derive_aes_key(quote);
    std::vector<fs::path> files;

    if (fs::is_regular_file(path)) {
        if (fs::path(path).extension() == ".enc")
            files.push_back(path);
    } else {
        for (auto& p : fs::recursive_directory_iterator(path)) {
            if (fs::is_regular_file(p) && p.path().extension() == ".enc")
                files.push_back(p.path());
        }
    }

    size_t total = files.size(), index = 0;
    for (const auto& file : files) {
        std::string input = file.string();
        std::string output = input.substr(0, input.size() - 4);

        decrypt_file(input, output, aes_key);
        if (delete_originals) fs::remove(input);

        progress = static_cast<float>(++index) / total;
    }
}
