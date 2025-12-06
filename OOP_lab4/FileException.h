#pragma once
#include "MyBaseException.h"

//помилка роботи з файлами
class FileException : public MyBaseException {
public:
    using MyBaseException::MyBaseException;
};

