#pragma once

#include "IndoorAttraction.h"
#include "OutdoorAttraction.h"
#include "Logging.h"
#include <filesystem>


//для роботи з файлами (статичний клас)
class File final {
public:
    //збереження списку доступних атракціонів
    static bool save_available(
        //куди зберігати
        const std::string& file_path,
        //які атракціони зберігати
        const std::vector<std::unique_ptr<Attraction>>& attractions
    );

    //завантаження списку доступних атракціонів
    static bool load_available_attraction(
        //шлях до файлу з атракціонами
        const std::string& file_path,
        //куди зберігати завантажені атракціони
        std::vector<std::unique_ptr<Attraction>>& downloaded_attractions
    );

    //збереження вибору користувача у файл 
    static bool save_selected(const std::string& user_name, const std::vector<std::unique_ptr<Attraction>>& selected);

    //вивести всі вибори всіх попередніх користувачів
    //хто і що обрав
    static void print_all_selections();

    //очищення файлу з доступними атракціонами
    static bool clear_available(const std::string& path);

    //отримання безпечного імені файлу на основі імені користувача
    static std::string correct_file_name(std::string name);

private:
    //створення атракціону відповідного типу на основі рядка
    static std::unique_ptr<Attraction> _read_attraction_type_(const std::string& line);
};

