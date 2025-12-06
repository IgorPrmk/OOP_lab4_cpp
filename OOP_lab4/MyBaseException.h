#pragma once

#include <exception>
#include <string>

//будь яка помилка
class MyBaseException : public std::exception {
public:
    //конструктор із забороною неявного конвертування
    //MyBaseException exception = "text"
    explicit MyBaseException(std::string error_message);

    //що за помилка
    const char* what() const noexcept override;

protected:
    //помилка
    std::string _error_message_;
};

