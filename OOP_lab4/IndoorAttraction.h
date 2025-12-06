#pragma once

#include "Attraction.h"

//атракціон у приміщенні
class IndoorAttraction final : public Attraction {
public:
    IndoorAttraction(const std::string& name, double price);

    std::string get_attraction_type() const override;

    std::unique_ptr<Attraction> clone() const override;

    //правильний запис атракціону у файл відповідно до типу
    std::string write_attraction_type() const override;
};
