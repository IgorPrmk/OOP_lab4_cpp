#include "UI.h"
#include "Park.h"

void UI::print_attractions(const std::vector<std::unique_ptr<Attraction>>& atractions) {
    std::cout << std::endl;
    std::cout << "-----------------------------------------" << std::endl;

    for (int i = 0; i < static_cast<int>(atractions.size()); ++i) {
        std::cout << 'N' << (i + 1) << ' ';
        std::cout << atractions[i]->print();
        std::cout << std::endl;
    }

    std::cout << "-----------------------------------------" << std::endl;
}

std::unique_ptr<Attraction> UI::create_appropriate_attraction_type() {
    std::cout << std::endl;
    std::cout << "Select the type of attraction:" << std::endl;
    std::cout << "1) Indoor attraction" << std::endl;
    std::cout << "2) Outdoor attraction with a temperature range" << std::endl;

    int attraction_type = int_in_range("Your choice (1 or 2): ", 1, 2);

    std::string name = input_correct_string("Name: ");
    double price = input_correct_double("Price ($): ", true);

    //створення відповідного атракціону
    if (attraction_type == 1) {
        return std::make_unique<IndoorAttraction>(name, price);
    }
    else {
        std::cout << "Enter the allowable temperature range (C)." << std::endl;
        double min_temperature = input_correct_double("Enter the minimum allowable temperature: ", false);
        double max_temperature = input_correct_double("Enter the maximum allowable temperature: ", false);
        return std::make_unique<OutdoorAttraction>(name, price, min_temperature, max_temperature);
    }
}

void UI::run(Park& park) {
    //спроба завантажити список доступних атракціонів з файлу "available_attractions.txt"
    if (!park.load_available_attraction()) {
        std::cout << "No file with a list of available attractions was found. You need to create a new list." << std::endl;
        int attraction_number = int_in_range("How many attractions should be added? (0..1000): ", 0, 1000);
        for (int i = 0; i < attraction_number; ++i) {
            std::cout << std::endl;
            std::cout << "Attration N" << (i + 1) << ':' << std::endl;
            park.add_available(UI::create_appropriate_attraction_type());
        }
        if (park.save_available()) {
            std::cout << "The list is saved in 'available_attractions.txt'." << std::endl;
        }
        else {
            std::cout << "Error saving the list of available attractions!" << std::endl;
        }
    }
    else {
        std::cout << "The list of available attractions has been loaded from the file." << std::endl;
    }

    while (true) {
        //показ меню
        _show_menu_();

        //отримання команди від користувача
        const int command = int_in_range("Enter command (0 to exit): ", 0, 13);

        if (command == 0) {
            std::cout << "See you later!" << std::endl;
            break;
        }

        //обробка команд
        _command_handler_(command, park);
    }
}

void UI::_show_menu_() {
    std::cout << std::endl;
    std::cout << "Attraction park" << std::endl;
    std::cout << "1) Show available attractions" << std::endl;
    std::cout << "2) Add attraction to available attractions" << std::endl;
    std::cout << "3) Save available attractions to a file" << std::endl;
    std::cout << "4) Select attractions (add to selected)" << std::endl;
    std::cout << "5) Show selected attractions" << std::endl;
    std::cout << "6) Calculate the common allowable temperature for selected outdoor attractions" << std::endl;
    std::cout << "7) Save your selection to a file" << std::endl;
    std::cout << "8) View all saved selections (who selected what)" << std::endl;
    std::cout << "9) Clear available attractions" << std::endl;
    std::cout << "10) Delete a specific available attraction" << std::endl;
    std::cout << "11) Remove a specific selected attraction" << std::endl;
    std::cout << "12) Clear all selected attractions" << std::endl;
    std::cout << "13) Show total price of selected attractions" << std::endl;
}

void UI::_command_handler_(const int command, Park& park) {
    switch (command) {
    case 1: {
        //вивести список доступних атракціонів
        park.print_available();
        break;
    }
    case 2: {
        //створення та додавання нового атракціону до списку доступних атракціонів
        auto attraction = UI::create_appropriate_attraction_type();
        park.add_available(std::move(attraction));
        std::cout << "The attraction has been added." << std::endl;
        break;
    }
    case 3: {
        //спроба зберегти список доступних атракціонів у файл
        if (park.save_available()) {
            std::cout << "The updated list of available attractions has been saved." << std::endl;
        }
        else {
            std::cout << "Error! The updated list of available attractions hasn't been saved!" << std::endl;
        }
        break;
    }
    case 4: {
        //якщо список доступних атракціонів порожній
        if (park.get_available_count() == 0) {
            std::cout << "The list of available attractions is empty." << std::endl;
            break;
        }

        //інакше вивести список доступних атракціонів
        park.print_available();

        std::cout << "Enter numbers to add attractions to your list of selected attractions. 0 to finish adding." << std::endl;

        //додавання атракціонів до списку вибраних атракціонів за номером
        while (true) {
            int attraction_n = int_in_range("N: ", 0, park.get_available_count());

            if (attraction_n == 0) {
                break;
            }

            if (park.select(attraction_n)) {
                std::cout << "Has been added to the list of selected attractions." << std::endl;
            }
            else {
                std::cout << "Attraction number is incorrect." << std::endl;
            }
        }

        break;
    }
    case 5: {
        //вивести список вибраних атракціонів
        park.print_selected();
        break;
    }
    case 6: {
        //обчислення спільної допустимої температури для вибраних Outdoor атракціонів
        park.common_outdoor_temperature();

        //якщо обчислити не вдалося
        if (!park.get_temperature_intersection().is_found) {
            std::cout << "No outdoor attractions selected or no common interval." << std::endl;
        }
        //якщо обчислити вдалося
        else {
            std::cout << "Common allowable temperature: "
                << park.get_temperature_intersection().min_temperature
                << " .. "
                << park.get_temperature_intersection().max_temperature
                << " C" << std::endl;
        }
        break;
    }
    case 7: {
        //ім'я користувача
        std::string username = input_correct_string("Enter your username: ");

        //спроба зберегти вибір користувача у файл
        try {
            if (park.save_selected(username)) {
                std::cout << "The selection is saved in the file 'selections/"
                    << File::correct_file_name(username) << ".txt'." << std::endl;
            }
            else {
                std::cout << "Failed to save selection!" << std::endl;
            }
        }
        catch (const MyLogicError& exception) {
            std::cout << "No selected attractions. Please select at least one attraction before saving." << std::endl;
            log_exception(exception);
        }
        catch (const MyBaseException& exception) {
            std::cout << "Failed to save selection!" << std::endl;
            log_exception(exception);
        }

        break;
    }
    case 8: {
        //вивести всі вибори всіх попередніх користувачів
        park.print_all_selections();
        break;
    }
    case 9: {
        //очищення списку доступних атракціонів
        if (park.clear_available()) {
            std::cout << "Available attractions cleared." << std::endl;
        }
        else {
            std::cout << "Failed to clear file with available attractions." << std::endl;
        }
        break;
    }
    case 10: {
        //якщо список доступних атракціонів порожній
        if (park.get_available_count() == 0) {
            std::cout << "The list of available attractions is empty." << std::endl;
            break;
        }

        park.print_available();

        //який атракціон видалити
        int attraction_n = int_in_range("Enter the number to delete: ", 1, park.get_available_count());

        //видалити конкретний доступний атракціон
        if (park.remove_available(attraction_n)) {
            std::cout << "The available attraction has been deleted." << std::endl;
        }
        else {
            std::cout << "Failed to delete the available attraction." << std::endl;
        }
        break;
    }
    case 11: {
        //якщо список вибраних атракціонів порожній
        if (park.get_selected_count() == 0) {
            std::cout << "The list of selected attractions is empty." << std::endl;
            break;
        }

        park.print_selected();

        //який атракціон скасувати
        int attraction_n = int_in_range("Enter the selected number to remove: ", 1, park.get_selected_count());

        //скасувати вибраний атракціон
        if (park.remove_selected(attraction_n)) {
            std::cout << "The selected attraction has been removed." << std::endl;
        }
        else {
            std::cout << "Incorrect number of selected attraction." << std::endl;
        }
        break;
    }
    case 12: {
        //скасувати всі вибрані атракціони
        park.clear_selected();
        std::cout << "All selected attractions have been cleared." << std::endl;
        break;
    }
    case 13: {
        std::cout << "Total price of selected attractions: $" << park.get_selected_total() << std::endl;
        break;
    }
    default:
        break;
    }
}