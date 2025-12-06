#include "Park.h"

Park::Park() : _available_path_("available_attractions.txt") {}

bool Park::load_available_attraction() {
    return File::load_available_attraction(_available_path_, _available_);
}

bool Park::save_available() const {
    try {
        return File::save_available(_available_path_, _available_);
    }
    catch (const MyBaseException& exception) {
        log_exception(exception);
        return false;
    }
}

void Park::add_available(std::unique_ptr<Attraction> attraction) {
    _available_.push_back(std::move(attraction));
}

bool Park::select(const int attraction_n) {

    //перевірка коректності номеру
    if (attraction_n <= 0 || attraction_n > static_cast<int>(_available_.size())) {
        return false;
    }

    _selected_.push_back(_available_[attraction_n - 1]->clone());

    return true;
}

void Park::clear_selected() {
    _selected_.clear();
}

void Park::common_outdoor_temperature() {

    //скидання результату
    _temperature_intersection_.min_temperature = 0.0;
    _temperature_intersection_.max_temperature = 0.0;
    _temperature_intersection_.is_found = false;

    //прохід по вибраних атракціонах
    for (const auto& current_selected : _selected_) {

        //спроба приведення поточного атракціону до OutdoorAttraction
        const auto* current_outdoor = dynamic_cast<const OutdoorAttraction*>(current_selected.get());

        //якщо поточний атракціон не OutdoorAttraction
        if (!current_outdoor) {
            continue;
        }

        //для першого знайденого OutdoorAttraction
        if (!_temperature_intersection_.is_found) {
            _temperature_intersection_.is_found = true;

            //беремо його температурний діапазон як стартовий перетин
            _temperature_intersection_.min_temperature = current_outdoor->get_min_temperature();
            _temperature_intersection_.max_temperature = current_outdoor->get_max_temperature();
        }
        else {
            //для наступних OutdoorAttraction беремо найбільше мінімальне та найменше максимальне значення
            _temperature_intersection_.min_temperature =
                std::max(_temperature_intersection_.min_temperature, current_outdoor->get_min_temperature());
            _temperature_intersection_.max_temperature =
                std::min(_temperature_intersection_.max_temperature, current_outdoor->get_max_temperature());
        }
    }

    //якщо не було знайдено жодного OutdoorAttraction
    //або не було перетину
    if (!_temperature_intersection_.is_found || _temperature_intersection_.min_temperature > _temperature_intersection_.max_temperature) {
        _temperature_intersection_.min_temperature = 0.0;
        _temperature_intersection_.max_temperature = 0.0;
        _temperature_intersection_.is_found = false;
        return;
    }

    _temperature_intersection_.is_found = true;
}

bool Park::save_selected(const std::string& user_name) const {
    if (_selected_.empty()) {
        if (g_current_log_language == LogLanguage::Ukrainian) {
            throw NoSelectionException("Park::save_selected: немає вибраних атракціонів для збереження");
        }
        else {
            throw NoSelectionException("Park::save_selected: no selected attractions to save");
        }
    }

    try {
        return File::save_selected(user_name, _selected_);
    }
    catch (const MyBaseException& exception) {
        log_exception(exception);
        return false;
    }
}

void Park::print_all_selections() {
    File::print_all_selections();
}

int Park::get_available_count() const {
    return static_cast<int>(_available_.size());
}

int Park::get_selected_count() const {
    return static_cast<int>(_selected_.size());
}

const TemperatureIntersection& Park::get_temperature_intersection() const {
    return _temperature_intersection_;
}

bool Park::clear_available() {
    try {
        if (File::clear_available(_available_path_)) {
            _available_.clear();
            return true;
        }
        return false;
    }
    catch (const MyBaseException& exception) {
        log_exception(exception);
        return false;
    }
}

bool Park::remove_available(const int attraction_n) {
    //якщо виходить за межі
    if (attraction_n <= 0 || attraction_n > static_cast<int>(_available_.size())) {
        return false;
    }

    //видалення атракціону зі списку доступних атракціонів
    _available_.erase(_available_.begin() + (attraction_n - 1));

    //збереження оновленого списку доступних атракціонів у файл
    try {
        return File::save_available(_available_path_, _available_);
    }
    catch (const MyBaseException& exception) {
        log_exception(exception);
        return false;
    }
}

bool Park::remove_selected(int attraction_n) {
    //якщо виходить за межі
    if (attraction_n <= 0 || attraction_n > static_cast<int>(_selected_.size())) {
        return false;
    }

    //видалення атракціону зі списку вибраних атракціонів
    _selected_.erase(_selected_.begin() + (attraction_n - 1));

    return true;
}

double Park::get_selected_total() const {

    //загальна вартість вибраних атракціонів
    double total = 0.0;

    //підрахунок загальної вартості
    for (const auto& current_selected : _selected_) {
        total += current_selected->get_price();
    }

    return total;
}

void Park::print_available() const {
    UI::print_attractions(_available_);
}

void Park::print_selected() const {
    UI::print_attractions(_selected_);
}