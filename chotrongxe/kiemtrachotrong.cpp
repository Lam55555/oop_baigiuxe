#include "kiemtrachotrong.h"
#include <fstream>
#include <iostream>
#include <sstream>

// ---------------- PhuongTien ----------------
PhuongTien::PhuongTien(const std::string& bienSo) : bienSo("CHUA_CO") {
    setBienSo(bienSo);
}

std::string PhuongTien::getBienSo() const {
    return bienSo;
}

bool PhuongTien::setBienSo(const std::string& bienSoMoi) {
    if (bienSoMoi.empty()) {
        return false;
    }
    bienSo = bienSoMoi;
    return true;
}

std::unique_ptr<PhuongTien> PhuongTien::taoTheoMaLoai(int maLoai, const std::string& bienSo) {
    switch (maLoai) {
        case 0:  return std::make_unique<XeDap>(bienSo);
        case 1:  return std::make_unique<XeMay>(bienSo);
        case 2:  return std::make_unique<OTo>(bienSo);
        default: return nullptr;
    }
}

// ---------------- XeDap ----------------
XeDap::XeDap(const std::string& bienSo) : PhuongTien(bienSo) {}
int XeDap::getSoSlot() const { return 1; }
int XeDap::getMaLoai() const { return 0; }
std::string XeDap::getTenLoai() const { return "Xe dap"; }

// ---------------- XeMay ----------------
XeMay::XeMay(const std::string& bienSo) : PhuongTien(bienSo) {}
int XeMay::getSoSlot() const { return 1; }
int XeMay::getMaLoai() const { return 1; }
std::string XeMay::getTenLoai() const { return "Xe may"; }

// ---------------- OTo ----------------
OTo::OTo(const std::string& bienSo) : PhuongTien(bienSo) {}
int OTo::getSoSlot() const { return 4; }
int OTo::getMaLoai() const { return 2; }
std::string OTo::getTenLoai() const { return "O to"; }

// ---------------- BaiDoXe ----------------
BaiDoXe::BaiDoXe(int maxSlot, const std::string& tenFileVe)
    : maxSlot(maxSlot > 0 ? maxSlot : 100), tenFileVe(tenFileVe) {
    taiDuLieuTuFile();
}

int BaiDoXe::getMaxSlot() const {
    return maxSlot;
}

void BaiDoXe::setMaxSlot(int maxSlotMoi) {
    if (maxSlotMoi > 0) {
        maxSlot = maxSlotMoi;
    }
}

std::string BaiDoXe::getTenFileVe() const {
    return tenFileVe;
}

int BaiDoXe::tinhSlotTheoMaLoai(int maLoai) {
    auto xe = PhuongTien::taoTheoMaLoai(maLoai);
    return xe ? xe->getSoSlot() : 1;
}

void BaiDoXe::taiDuLieuTuFile() {
    danhSachXe.clear();
    std::ifstream file(tenFileVe);
    if (!file) {
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        // Dinh dang: maVe | bienSo | loai | tgVao | tgRa
        size_t p1 = line.find('|');
        size_t p2 = (p1 == std::string::npos) ? std::string::npos : line.find('|', p1 + 1);
        size_t p3 = (p2 == std::string::npos) ? std::string::npos : line.find('|', p2 + 1);
        if (p1 == std::string::npos || p2 == std::string::npos) continue;

        std::string bienSo = line.substr(p1 + 1, p2 - p1 - 1);
        std::string loaiStr = line.substr(p2 + 1, (p3 == std::string::npos ? line.size() : p3) - (p2 + 1));

        // Trim khoang trang co ban
        while (!bienSo.empty() && bienSo.front() == ' ') bienSo.erase(bienSo.begin());
        while (!bienSo.empty() && bienSo.back() == ' ') bienSo.pop_back();

        try {
            int maLoai = std::stoi(loaiStr);
            auto xe = PhuongTien::taoTheoMaLoai(maLoai, bienSo.empty() ? "KHONG_BIEN" : bienSo);
            if (xe) {
                danhSachXe.push_back(std::move(xe));
            }
        } catch (...) {
            continue;
        }
    }
}

int BaiDoXe::getSoSlotDaDung() const {
    int tong = 0;
    for (const auto& xe : danhSachXe) {
        tong += xe->getSoSlot(); // Da hinh
    }
    return tong;
}

int BaiDoXe::getSoChoTrong() const {
    int conLai = maxSlot - getSoSlotDaDung();
    return conLai > 0 ? conLai : 0;
}

bool BaiDoXe::conChoChoXe(const PhuongTien& xe) const {
    return getSoSlotDaDung() + xe.getSoSlot() <= maxSlot;
}

bool BaiDoXe::themXe(std::unique_ptr<PhuongTien> xe) {
    if (!xe) return false;
    if (!conChoChoXe(*xe)) {
        std::cout << "Khong du slot cho " << xe->getTenLoai()
                  << "! Can " << xe->getSoSlot()
                  << " slot, hien con " << getSoChoTrong() << " slot.\n";
        return false;
    }
    danhSachXe.push_back(std::move(xe));
    return true;
}

void BaiDoXe::hienThiChiTietChoTrong() const {
    int daDung = getSoSlotDaDung();
    int conLai = getSoChoTrong();

    std::cout << "\n===== TRANG THAI BAI DO XE =====\n";
    std::cout << "Tong so xe dang gui: " << danhSachXe.size() << "\n";
    std::cout << "Da dung: " << daDung << "/" << maxSlot << " slot\n";
    std::cout << "Con trong: " << conLai << " slot\n";
    std::cout << "Co the nhan them: toi da " << (conLai / 4) << " o to (4 slot) hoac "
              << conLai << " xe may/xe dap (1 slot)\n";
}

void BaiDoXe::thongKeTheoLoai() const {
    int demXeDap = 0, demXeMay = 0, demOTo = 0;
    for (const auto& xe : danhSachXe) {
        switch (xe->getMaLoai()) {
            case 0: demXeDap++; break;
            case 1: demXeMay++; break;
            case 2: demOTo++; break;
            default: break;
        }
    }

    std::cout << "\n===== THONG KE THEO LOAI XE =====\n";
    std::cout << "Xe dap (1 slot/xe): " << demXeDap << " xe (" << demXeDap * 1 << " slot)\n";
    std::cout << "Xe may (1 slot/xe): " << demXeMay << " xe (" << demXeMay * 1 << " slot)\n";
    std::cout << "O to   (4 slot/xe): " << demOTo << " xe (" << demOTo * 4 << " slot)\n";
}