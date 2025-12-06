#pragma once

#include "Attraction.h"

//атракціон на відкритому повітрі
class OutdoorAttraction final : public Attraction {
public:
    OutdoorAttraction(
        const std::string& name,
        const double price,
        double minTemperature,
        double maxTemperature
    );

    double get_min_temperature() const;

    double get_max_temperature() const;

    void set_min_temperature(const double new_min_temperature);

    void set_max_temperature(const double new_max_temperature);

    std::string get_attraction_type() const override;

    std::unique_ptr<Attraction> clone() const override;

    //правильний запис атракціону у файл відповідно до типу
    std::string write_attraction_type() const override;

    std::string print() const override;

private:
    double _min_temperature_;
    double _max_temperature_;
};

