#include "IndoorAttraction.h"

IndoorAttraction::IndoorAttraction(const std::string& name, double price)
    : Attraction(name, price) {
}

std::string IndoorAttraction::get_attraction_type() const {
    return "Indoor";
}

std::unique_ptr<Attraction> IndoorAttraction::clone() const {
    return std::make_unique<IndoorAttraction>(*this);
}

std::string IndoorAttraction::write_attraction_type() const {
    //Indoor   |   Name    |   Price
    std::ostringstream output_stream;
    output_stream << "Indoor|" << get_name() << "|" << get_price();
    return output_stream.str();
}
