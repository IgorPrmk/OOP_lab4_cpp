#pragma once
#include "MyBaseException.h"

//логічна помилка: неправильні дії користувача або програми
class MyLogicError : public MyBaseException {
public:
    using MyBaseException::MyBaseException;
};