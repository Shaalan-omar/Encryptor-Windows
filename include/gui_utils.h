#pragma once
#include <string>

void run_folder_operation(const std::string& folder_path, const std::string& quote, bool encrypt, float& progress);
void run_single_file(const std::string& file_path, const std::string& quote, bool encrypt, float& progress);
void gui_encrypt_path(const std::string& path, const std::string& quote, bool is_folder, float& progress);
void gui_decrypt_path(const std::string& path, const std::string& quote, bool is_folder, float& progress);