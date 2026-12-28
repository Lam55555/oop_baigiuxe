#include <iostream>
#include <string>
#include <stdexcept>

class BienSoXe {
private:
    std::string value;
public:
    BienSoXe() = default;
    explicit BienSoXe(std::string v) { setValue(std::move(v)); }
    void setValue(std::string v) {
        if (v.empty()) throw std::invalid_argument("Bien so rong");
        if (v.size() > 9) throw std::invalid_argument("Bien so qua 9 ky tu");
        value = std::move(v);
    }

    const std::string& getValue() const { return value; }
};

class LoaiXe{
public:
    enum MyEnum
    {
        XE_DAP,
        XE_MAY,
        O_TO
    };
private:
    MyEnum loai;
public:
    LoaiXe() : loai(XE_MAY) {}
    LoaiXe(MyEnum l) : loai(l) {}
    MyEnum getLoai() const { return loai; }
};

