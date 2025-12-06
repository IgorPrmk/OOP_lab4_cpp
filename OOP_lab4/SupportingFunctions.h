#pragma once

#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>

//очищення потоку вводу
void clear_input_buffer();

//перевірка введенного цілого числа у вказаному діапазоні [min, max]
int int_in_range(const std::string& text, const int min, const int max);

//ввід дробового числа з не більше 2 десятковими
double input_correct_double(const std::string& text, const bool positive);

//введення та перевірка введеного рядка
std::string input_correct_string(const std::string& text);

//перетворення double у string
std::string double_to_string(const double value);