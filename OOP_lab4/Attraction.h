#pragma once

#include "SupportingFunctions.h"

//абстрактний атракціон
class Attraction {
public:
    virtual ~Attraction() = default;

    const std::string& get_name() const;

    double get_price() const;

    virtual std::string get_attraction_type() const = 0;

    virtual std::unique_ptr<Attraction> clone() const = 0;

    //правильний запис атракціону у файл відповідно до типу
    virtual std::string write_attraction_type() const = 0;

    //виведення інформації про атракціон
    virtual std::string print() const;

protected:
    Attraction(std::string name, const double price);

private:
    std::string _name_;
    double _price_;
};

