#pragma once

#include "library_binding.hpp"
#include <memory>
#include <string_view>
namespace LLSup {
void handle_command_load(std::string_view line,
                         std::unique_ptr<LB::LibLoaderX> &lib_loader_x);
void handle_command_call(std::string_view line,
                         std::unique_ptr<LB::LibLoaderX> &lib_loader_x);
} // namespace LLSup
