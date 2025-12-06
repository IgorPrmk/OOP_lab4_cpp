#pragma once
#include "MyLogicError.h"

//помилка відсутності вибраних атракціонів
class NoSelectionException : public MyLogicError {
public:
    using MyLogicError::MyLogicError;
};

