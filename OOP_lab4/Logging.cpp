#include "Logging.h"

//поточна мова логування (за замовчуванням: англійська)
LogLanguage g_current_log_language = LogLanguage::English;

//встановлення мови логування
void set_log_language(const LogLanguage& language) {
    g_current_log_language = language;
}

//перенаправлення помилок у файл
void error_to_file(const std::string& file_path) {
    //файл з помилками створюється один раз
    //додавання помилок в кінець файлу
    static std::ofstream log_file(file_path, std::ios::app);

    //якщо файл не вдалося відкрити
    if (!log_file) {
        if (g_current_log_language == LogLanguage::Ukrainian) {
            throw FileOpenException("error_to_file: не вдалося відкрити файл з помилками '" + file_path + "'");
        }
        else {
            throw FileOpenException("error_to_file: cannot open log file '" + file_path + "'");
        }
    }

    //використання того самого буфера, що і файл
    //помилки в файл, а не в консоль
    std::cerr.rdbuf(log_file.rdbuf());
}

//виключення з урахуванням мови
void log_exception(const MyBaseException& exception) {
    if (g_current_log_language == LogLanguage::Ukrainian) {
        std::cerr << "Виняток: " << exception.what() << std::endl;
    }
    else {
        std::cerr << "Exception: " << exception.what() << std::endl;
    }
}

//налаштування мови для помилок та куди виводити їх (консоль, файл)
void configure_logging() {
    std::cout << "Select log language:" << std::endl;
    std::cout << "1) Ukrainian" << std::endl;
    std::cout << "2) English" << std::endl;
    int language = int_in_range("Your choice: ", 1, 2);
    if (language == 1) {
        set_log_language(LogLanguage::Ukrainian);
    }
    else {
        set_log_language(LogLanguage::English);
    }

    std::cout << std::endl;
    std::cout << "Where to output errors?" << std::endl;
    std::cout << "1) Console" << std::endl;
    std::cout << "2) File" << std::endl;
    int output = int_in_range("Your choice: ", 1, 2);
    if (output == 2) {
        error_to_file("errors.txt");
    }
}