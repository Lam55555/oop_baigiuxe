#ifndef BIENSOXE_H
#define BIENSOXE_H

#include <iostream>
#include <string>
#include <stdexcept>
#include <utility>

class BienSoXe {
private:
    std::string value;
public:
    BienSoXe() = default;
    explicit BienSoXe(std::string v) { setValue(std::move(v)); }
    void setValue(std::string v);
    const std::string& getValue() const { return value; }
};

#endif // BIENSOXE_H