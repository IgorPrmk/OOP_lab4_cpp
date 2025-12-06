#pragma once

#include "IndoorAttraction.h"
#include "OutdoorAttraction.h"
#include "Logging.h"
#include "MyLogicError.h"
#include <vector>

class Park;

//для роботи з інтерфейсом (статичний клас)
class UI final {
public:
    //виведення списку атракціонів
    static void print_attractions(const std::vector<std::unique_ptr<Attraction>>& atractions);

    //створення актракціону відповідного типу
    static std::unique_ptr<Attraction> create_appropriate_attraction_type();

    //запуск інтерфейсу
    static void run(Park& park);

private:
    //показ меню
    static void _show_menu_();

    //обробка команд
    static void _command_handler_(const int command, Park& park);
};

