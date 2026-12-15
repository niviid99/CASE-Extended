#include "library_binding.hpp"

using namespace LB;

Result<LibLoaderX> LibLoaderX::load(std::string_view filename) {
    std::unique_ptr<LibLoaderX> self = std::make_unique<LibLoaderX>();
    self->m_dylibhandler = dlopen(filename.data(), RTLD_NOW);
    if (self->m_dylibhandler == nullptr) {
        return Result<LibLoaderX>::Err();
    }
    return Result<LibLoaderX>::Ok(std::move(self));
}

LibLoaderX::~LibLoaderX() {
    if (m_dylibhandler != nullptr) {
        dlclose(m_dylibhandler);
    }
}

SimpleResult LibLoaderX::sym_and_call(std::string_view function_name, std::string_view arg) {
    LibLoaderFunction symed = (LibLoaderFunction)dlsym(m_dylibhandler, function_name.data());
    if (symed != nullptr) {
        unsigned char buffer[512]{};
        memcpy(buffer, arg.data(), arg.size() > 512 ? 512 : arg.size());
        symed(buffer, arg.size() > 512 ? 512 : arg.size());
        return SimpleResult::Ok;
    } else {
        return SimpleResult::Err;
    }
}
