#pragma once

#include <cstring>
#include <dlfcn.h>
#include <memory>
#include <string_view>

namespace LB {

using LibLoaderFunction = void (*)(const unsigned char *, unsigned int);

template <typename T> class Result {
  public:
    static Result Ok(std::unique_ptr<T> value) {
        Result<T> x;
        x.m_isok = true;
        x.m_value = std::move(value);
        return x;
    }
    static Result Err() {
        Result<T> x;
        x.m_isok = false;
    }

    bool is_ok() { return m_isok; }
    std::unique_ptr<T> get() { return std::move(m_value); }

  private:
    bool m_isok;
    std::unique_ptr<T> m_value = nullptr;
};

enum class SimpleResult { Ok, Err };

class LibLoaderX {
  public:
    static Result<LibLoaderX> load(std::string_view filename);

    ~LibLoaderX();

    SimpleResult sym_and_call(std::string_view function_name, std::string_view arg);

  private:
    void *m_dylibhandler = nullptr;
};
}; // namespace LB
