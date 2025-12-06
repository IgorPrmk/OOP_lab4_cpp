#include "OutdoorAttraction.h"

OutdoorAttraction::OutdoorAttraction(const std::string& name, double price, double min_temperature, double max_temperature)
    : Attraction(name, price), _min_temperature_(min_temperature), _max_temperature_(max_temperature) {
    //якщо користувач перплутав мінімальну і максимальну температуру
    if (_min_temperature_ > _max_temperature_) {
        std::swap(_min_temperature_, _max_temperature_);
    }
}

double OutdoorAttraction::get_min_temperature() const {
    return _min_temperature_;
}

double OutdoorAttraction::get_max_temperature() const {
    return _max_temperature_;
}

void OutdoorAttraction::set_min_temperature(const double new_min_temperature) {
    _min_temperature_ = new_min_temperature;

    if (_min_temperature_ > _max_temperature_) {
        std::swap(_min_temperature_, _max_temperature_);
    }
}

void OutdoorAttraction::set_max_temperature(const double new_max_temperature) {
    _max_temperature_ = new_max_temperature;

    if (_min_temperature_ > _max_temperature_) {
        std::swap(_min_temperature_, _max_temperature_);
    }
}

std::string OutdoorAttraction::get_attraction_type() const {
    return "Outdoor";
}

std::unique_ptr<Attraction> OutdoorAttraction::clone() const {
    return std::make_unique<OutdoorAttraction>(*this);
}

std::string OutdoorAttraction::write_attraction_type() const {
    //Outdoor   |   Name    |   Price   |   min_temperature   |   max_temperature
    std::ostringstream outputStream;
    outputStream << "Outdoor|" << get_name() << '|' << get_price() << '|' << _min_temperature_ << '|' << _max_temperature_;
    return outputStream.str();
}

std::string OutdoorAttraction::print() const {
    return Attraction::print() + "  (temperature: " + double_to_string(_min_temperature_) + " ... " + double_to_string(_max_temperature_) + " C)";
}