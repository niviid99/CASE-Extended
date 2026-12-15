#include "libloader_sup.hpp"
#include "library_binding.hpp"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <ostream>
#include <string>
#include <string_view>
#include <vector>

std::vector<std::string> split_whitespaces(std::string_view line) {
    std::vector<std::string> result;
    auto is_space = [](unsigned char c) { return std::isspace(c); };

    auto it = line.begin();
    while (it != line.end()) {
        auto word_start = std::find_if_not(it, line.end(), is_space);
        if (word_start == line.end())
            break;

        auto word_end = std::find_if(word_start, line.end(), is_space);

        result.emplace_back(word_start, word_end);
        it = word_end;
    }

    return result;
}

void LLSup::handle_command_load(std::string_view line,
                                std::unique_ptr<LB::LibLoaderX> &lib_loader_x) {
    auto splited = split_whitespaces(line);
    if (splited.size() == 2) {
        auto llx = LB::LibLoaderX::load(splited[1]);
        if (!llx.is_ok()) {
            std::cerr << "FATAL: Failed to load library '" << splited[1] << "'\n";
            std::cerr << std::flush;
            std::exit(1488);
        } else {
            auto value = llx.get();
            if (value == nullptr) {
                std::cerr << "PANIC: VALUE IS NULLPTR HERE: \n"
                          << R"(
void LLSup::handle_command_load(std::string_view line,
                                std::unique_ptr<LB::LibLoaderX> &lib_loader_x) {
  auto splited = split_whitespaces(line);
  if (splited.size() == 2) {
    auto llx = LB::LibLoaderX::load(splited[1]);
    if (!llx.is_ok()) {
      std::cerr << "FATAL: Failed to load library '" << splited[1] << "'\n";
      std::cerr << std::flush;
      std::exit(1488);
    } else {
      auto value = llx.get();
      if (value == nullptr) { // <<<
        )" << "\n";
                std::cerr << std::flush;
                std::exit(67);
            }
            lib_loader_x = std::move(value);
            std::cout << "Loaded library: '" << splited[1] << "'\n";
            std::cout << std::flush;
        }
    }
}

void LLSup::handle_command_call(std::string_view line,
                                std::unique_ptr<LB::LibLoaderX> &lib_loader_x) {
    if (lib_loader_x == nullptr) {
        std::cerr << "FATAL: can't call function because library is not loaded\n";
        std::cerr << std::flush;
        std::exit(1488);
    } else {
        auto splited = split_whitespaces(line);
        if (splited.size() == 3) {
            auto result = lib_loader_x->sym_and_call(splited[1], splited[2]);
            if (result == LB::SimpleResult::Err) {
                std::cerr << "Failed to call function '" << splited[1] << "'\n";
                std::cerr << std::flush;
                std::exit(228);
            }
        }
    }
}
