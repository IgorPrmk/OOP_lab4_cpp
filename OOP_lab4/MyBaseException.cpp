#include "MyBaseException.h"

MyBaseException::MyBaseException(std::string error_message)
	: _error_message_(std::move(error_message)) { }

const char* MyBaseException::what() const noexcept {
    return _error_message_.c_str();
}

