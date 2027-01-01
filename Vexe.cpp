#include "Vexe.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <utility>

namespace {
    std::string toLowerCopy(std::string s) {
        std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });
        return s;
    }

    bool isBlank(const std::string& s) {
        return std::all_of(s.begin(), s.end(), [](unsigned char c) {
            return std::isspace(c) != 0;
        });
    }
}

bool VeXe::laGioHopLe(const std::string& tg) {
    if (tg.empty()) {
        return false;
    }

    size_t viTriHaiCham = std::string::npos;
    for (size_t i = 0; i < tg.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(tg[i]);
        if (c == ':') {
            if (viTriHaiCham != std::string::npos) {
                return false;
            }
            viTriHaiCham = i;
        } else if (!std::isdigit(c)) {
            return false;
        }
    }

    if (viTriHaiCham == std::string::npos) {
        if (tg.size() > 2) return false;
        int gio = std::stoi(tg);
        return gio >= 0 && gio <= 23;
    }


    if (viTriHaiCham == 0 || viTriHaiCham == tg.size() - 1) {
        return false;
    }

    std::string phanGio = tg.substr(0, viTriHaiCham);
    std::string phanPhut = tg.substr(viTriHaiCham + 1);
    if (phanGio.size() > 2 || phanPhut.size() > 2) {
        return false;
    }

    int gio = std::stoi(phanGio);
    int phut = std::stoi(phanPhut);
    return (gio >= 0 && gio <= 23) && (phut >= 0 && phut <= 59);
}


bool VeXe::laSoGioHopLe(double soGio) {
    return std::isfinite(soGio) && soGio >= 0.0;
}

VeXe::VeXe(std::string maVe, std::unique_ptr<Xe> xe, std::string thoiGianVao)
    : maVe(std::move(maVe)),
      xe(std::move(xe)),
      thoiGianVao(std::move(thoiGianVao)),
      thoiGianRa(""),
      phiGui(0.0),
      dangGui(true) {

    if (isBlank(this->maVe)) {
        throw std::invalid_argument("Ma ve khong duoc rong");
    }
    if (this->xe == nullptr) {
        throw std::invalid_argument("Doi tuong xe khong duoc rong (null)");
    }
    if (!laGioHopLe(this->thoiGianVao)) {
        throw std::invalid_argument("Thoi gian vao khong hop le (VD: 08:30, 8:30, 8)");
    }
}

bool VeXe::checkout(const std::string& tgRa, double soGio) {
    if (!dangGui) {
        return false;
    }
    if (!laGioHopLe(tgRa) || !laSoGioHopLe(soGio)) {
        return false;
    }

    thoiGianRa = tgRa;
    phiGui = xe->tinhPhi(soGio);
    dangGui = false;
    return true;
}

bool VeXe::khopTieuChi(const std::string& tuKhoaMaVe,
                       const std::string& tuKhoaBienSo,
                       const std::string& loaiXe,
                       int trangThai) const {
    if (!isBlank(tuKhoaMaVe)) {
        if (toLowerCopy(maVe).find(toLowerCopy(tuKhoaMaVe)) == std::string::npos) {
            return false;
        }
    }

    if (!isBlank(tuKhoaBienSo)) {
        std::string bs = xe->getBienSo().getValue();
        if (toLowerCopy(bs).find(toLowerCopy(tuKhoaBienSo)) == std::string::npos) {
            return false;
        }
    }

    if (!isBlank(loaiXe)) {
        if (toLowerCopy(xe->tenLoai()) != toLowerCopy(loaiXe)) {
            return false;
        }
    }

    if (trangThai == 1 && !dangGui) return false;
    if (trangThai == 0 && dangGui) return false;

    return true;
}

void VeXe::inThongTin() const {
    std::cout << "Ma ve: " << maVe << "\n";
    xe->inThongTin();
    std::cout << "Thoi gian vao: " << thoiGianVao << "\n";
    std::cout << "Trang thai: " << (dangGui ? "Dang gui" : "Da ra") << "\n";
    if (!dangGui) {
        std::cout << "Thoi gian ra: " << thoiGianRa << "\n";
        std::cout << "Phi gui: " << phiGui << " VND\n";
    }
}