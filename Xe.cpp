#include "Xe.h"
#include <algorithm>

std::string dinhDangBS(std::string s) {
    s.erase(
        std::remove_if(s.begin(), s.end(), [](unsigned char ch) {
            return std::isspace(ch) != 0;
        }),
        s.end()
    );
    if (s.empty()) throw std::invalid_argument("Bien so rong");
    if (s.size() > 10) throw std::invalid_argument("Bien so qua 10 ky tu");

    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
        return static_cast<char>(std::toupper(c));
    });
    return s;
}

bool hopLeKyTuBS(const std::string& s) {
    for (unsigned char ch : s) {
        bool isDigit = (ch >= '0' && ch <= '9');
        bool isAlpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool isDash  = (ch == '-');
        if (!isDigit && !isAlpha && !isDash) {
            return false;
        }
    }
    return true;
}

Xe::Xe(BienSoXe bs) : bienSo(std::move(bs)) {}

void BienSoXe::setValue(std::string v){
    v = dinhDangBS(v);
    if (!hopLeKyTuBS(v)) throw std::invalid_argument("Bien so chua ky tu khong hop le");
    value = std::move(v);
}

