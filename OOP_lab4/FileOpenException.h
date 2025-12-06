#pragma once
#include "FileException.h"

//помилка відкриття файлу
class FileOpenException : public FileException {
public:
    using FileException::FileException;
};

