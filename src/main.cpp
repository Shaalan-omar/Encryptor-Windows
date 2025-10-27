// main.cpp
#define SDL_MAIN_HANDLED
#include <windows.h>  // ✅ Required for WinMain
#include <iostream>
#include <vector>
#include <string>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <chrono>

#include <sodium.h>
#include <SDL.h>

#include "quote_utils.h"
#include "crypto_utils.h"
#include "gui.h"
#include "key_utils.h"

namespace fs = std::filesystem;

// ────────────────────────────────────────────────
// Helper: current timestamp for logs
std::string current_timestamp() {
    auto now = std::chrono::system_clock::now();
    auto in_time = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&in_time), "[%Y-%m-%d %H:%M:%S] ");
    return ss.str();
}

// ────────────────────────────────────────────────
// Shared logic extracted into function for reuse
int run_usb_encryptor() {
    if (sodium_init() < 0) {
        std::cerr << "[ERROR] libsodium initialization failed!\n";
        return 1;
    }

    std::string path;
    std::cout << "Enter file OR folder path (e.g. E:\\\\MyUSB or E:\\\\MyUSB\\\\file.txt): ";
    std::getline(std::cin, path);

    if (!fs::exists(path)) {
        std::cerr << "[ERROR] Invalid path.\n";
        return 1;
    }

    std::string log_dir = fs::is_directory(path) ? path : fs::path(path).parent_path().string();
    std::string log_path = log_dir + "/usb_encryptor_log.txt";
    std::ofstream log_file(log_path, std::ios::app);
    if (!log_file) {
        std::cerr << "[ERROR] Cannot create log file.\n";
        return 1;
    }

    auto log = [&](const std::string& msg) {
        std::string line = current_timestamp() + msg;
        std::cout << line << "\n";
        log_file << line << "\n";
    };

    log("[INFO] Path selected: " + path);

    std::string user_quote;
    std::cout << "Enter a quote to use as part of the encryption key:\n> ";
    std::getline(std::cin, user_quote);

    auto aes_key = derive_aes_key(user_quote);
    std::stringstream key_hex;
    for (int i = 0; i < 16; ++i)
        key_hex << std::hex << static_cast<int>(aes_key[i]) << " ";
    log("[KEY] AES-256 key derived. First 16 bytes: " + key_hex.str());

    char mode;
    std::cout << "Encrypt or Decrypt? (e/d): ";
    std::cin >> mode;
    std::cin.ignore();

    std::vector<fs::path> files;
    if (fs::is_regular_file(path)) {
        files.push_back(path);
    } else {
        for (auto& p : fs::recursive_directory_iterator(path)) {
            if (fs::is_regular_file(p))
                files.push_back(p.path());
        }
    }

    if (files.empty()) {
        log("[ERROR] No files found to process.");
        return 1;
    }

    log("[INFO] Found " + std::to_string(files.size()) + " file(s) to process.");

    size_t index = 0;
    if (mode == 'e') {
        log("[INFO] Starting encryption...");
        for (auto& file : files) {
            if (file.extension() == ".enc") {
                log("[SKIP] Already encrypted, skipping: " + file.string());
                continue;
            }
            ++index;
            std::string in = file.string();
            std::string out = in + ".enc";
            log("[PROGRESS] Encrypting " + std::to_string(index) + " of " + std::to_string(files.size()) + ": " + in);

            if (encrypt_file(in, out, aes_key)) {
                log("[OK] Encrypted: " + in);
                fs::remove(in);
            } else {
                log("[FAIL] Encryption failed for: " + in);
            }
        }
    } else if (mode == 'd') {
        log("[INFO] Starting decryption...");
        for (auto& file : files) {
            if (file.extension() != ".enc") continue;
            ++index;
            std::string in = file.string();
            std::string out = in.substr(0, in.size() - 4);
            log("[PROGRESS] Decrypting " + std::to_string(index) + " of " + std::to_string(files.size()) + ": " + in);

            if (decrypt_file(in, out, aes_key)) {
                log("[OK] Decrypted: " + in);
                fs::remove(in);
            } else {
                log("[FAIL] Decryption failed for: " + in);
            }
        }
    } else {
        log("[ERROR] Unknown mode. Use 'e' or 'd'.");
        return 1;
    }

    log("[INFO] Done.");
    log_file.close();
    return 0;
}

// ────────────────────────────────────────────────
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    run_gui();
    return 0;
}
