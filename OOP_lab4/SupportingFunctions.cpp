#include "SupportingFunctions.h"

//очищення потоку вводу
void clear_input_buffer() {
    std::cin.clear();               //очищення стану помилки
    std::cin.ignore(INT_MAX, '\n'); //очищення INT_MAX-символів в буфері до '\n'
}

//перевірка введенного цілого числа у вказаному діапазоні [min, max]
int int_in_range(const std::string& text, const int min, const int max) {
    while (true) {
        //повторення тексту запиту
        std::cout << text;

        //введене ціле число
        int number;

        //якщо коректно введено ціле число у вказаному діапазоні
        if (std::cin >> number && number >= min && number <= max) {
            clear_input_buffer();
            //то повертаємо його
            return number;
        }

        //інакше повідомляємо про помилку вводу
        std::cout << "Input error! Enter a number between [" << min << ", " << max << "]." << std::endl;
        clear_input_buffer();
    }
}

//ввід дробового числа з не більше 2 десятковими
double input_correct_double(const std::string& text, const bool positive = true) {
    while (true) {
        //повторення тексту запиту
        std::cout << text;

        //введений рядок
        std::string input;

        //якщо рядок не вдалося прочитати
        if (!std::getline(std::cin, input)) {
            clear_input_buffer();
            continue;
        }

        //якщо рядок не порожній
        if (input.empty()) {
            continue;
        }

        //чи вдається засунути в double
        try {
            double value = std::stod(input);

            //якщо потрібне невід’ємне число
            if (positive && value < 0.0) {
                std::cout << "Input error. Enter a non-negative number." << std::endl;
                continue;
            }

            //позиція крапки у введеному рядку
            const size_t dot_position = input.find('.');

            //якщо крапка присутня у введеному рядку
            if (dot_position != std::string::npos) {

                //кількість знаків після крапки = довжина рядка - кількість символів до крапки
                size_t decimals = input.size() - dot_position - 1;

                //видалення зайвих нулів у кінці рядка
                while (decimals > 0 && input.back() == '0') {
                    input.pop_back();
                    --decimals;
                }

                //якщо кількість знаків після крапки більша за 2
                if (decimals > 2) {
                    std::cout << "You can only enter up to two decimal places." << std::endl;
                    continue;
                }
            }

            return value;
        }
        catch (...) {
            std::cout << "Input error. Please enter a number." << std::endl;
            continue;
        }
    }
}

//введення та перевірка введеного рядка
std::string input_correct_string(const std::string& text) {
    while (true) {
        //повторення тексту запиту
        std::cout << text;

        //введений рядок
        std::string input;

        //якщо рядок не вдалося прочитати
        if (!std::getline(std::cin, input)) {
            clear_input_buffer();
            continue;
        }

        //якщо рядок не порожній
        if (!input.empty()) {
            return input;
        }
    }
}

//перетворення double у string
std::string double_to_string(const double value) {
    std::ostringstream output_stream;

    output_stream << std::fixed << std::setprecision(2) << value;
    std::string result = output_stream.str();

    //видалення зайвих нулів та '.' у кінці рядка
    if (result.find('.') != std::string::npos) {
        while (result.back() == '0') {
            result.pop_back();
        }
        if (result.back() == '.') {
            result.pop_back();
        }
    }

    return result;
}