#include <mlmc/mlmc_except.hpp>

using namespace evolvix;

MLMCExcept::MLMCExcept() : message("") {}

MLMCExcept::~MLMCExcept() {}

MLMCExcept::MLMCExcept(const char* message) : message(message) {}

const char* MLMCExcept::what() const throw() {
        return message.c_str();
}
