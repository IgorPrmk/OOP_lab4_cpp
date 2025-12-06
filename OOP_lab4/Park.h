#pragma once

#include "File.h"
#include "UI.h"
#include "NoSelectionException.h"

//спільна допустима температура для Outdoor атракціонів
struct TemperatureIntersection final {
    double min_temperature = 0.0;
    double max_temperature = 0.0;
    bool is_found = false; //true - якщо є перетин і хоча б один атракціон
};

//парк з атракціонами
class Park final {
public:
    Park();

    //завантажити список доступних атракціонів з файлу
    bool load_available_attraction();

    //зберегти список доступних атракціонів у файл
    bool save_available() const;

    //додати актракціон до списку доступних атракціонів
    void add_available(std::unique_ptr<Attraction> attraction);

    //додати атракціон до списку вибраних атракціонів за номером із списку доступних атракціонів
    bool select(int attraction_n);

    //скасувати всі вибрані атракціони
    void clear_selected();

    //вивести доступні атракціони
    void print_available() const;

    //вивести вибрані атракціони
    void print_selected() const;

    //обчислення спільної допустимої температури для вибраних Outdoor атракціонів
    void common_outdoor_temperature();

    //збереження вибору користувача у файл
    bool save_selected(const std::string& user_name) const;

    //вивести всі вибори всіх попередніх користувачів
    //хто і що обрав
    void print_all_selections();

    //кількість доступних атракціонів
    int get_available_count() const;

    //кількість вибраних атракціонів
    int get_selected_count() const;

    //отримання спільної допустимої температури для вибраних Outdoor атракціонів
    const TemperatureIntersection& get_temperature_intersection() const;

    //очищення списку доступних атракціонів
    bool clear_available();

    //видалити конкретний доступний атракціон
    bool remove_available(const int attraction_n);

    //скасувати вибраний атракціон
    bool remove_selected(const int attraction_n);

    //загальна вартість вибраних атракціонів
    double get_selected_total() const;

private:
    std::vector<std::unique_ptr<Attraction>> _available_;
    std::vector<std::unique_ptr<Attraction>> _selected_;
    std::string _available_path_;
    TemperatureIntersection _temperature_intersection_;
};

