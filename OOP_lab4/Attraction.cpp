#include "Attraction.h"

const std::string& Attraction::get_name() const {
    return _name_;
}

double Attraction::get_price() const {
    return _price_;
}

std::string Attraction::print() const {
    return get_name() + "  $" + double_to_string(get_price());
}

Attraction::Attraction(std::string name, const double price)
    : _name_(std::move(name)), _price_(price) {
}