#pragma once

#include "FileOpenException.h"
#include "SupportingFunctions.h"
#include <fstream>


//мова логування
enum class LogLanguage {
    Ukrainian,
    English
};

//поточна мова логування (за замовчуванням: англійська)
extern LogLanguage g_current_log_language;

//встановлення мови логування
void set_log_language(const LogLanguage& language);

//перенаправлення помилок у файл
void error_to_file(const std::string& file_path);

//виключення з урахуванням мови
void log_exception(const MyBaseException& exception);

//налаштування мови для помилок та куди виводити їх (консоль, файл)
void configure_logging();