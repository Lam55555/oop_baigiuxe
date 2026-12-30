#include "baidoxe.h"
#include <algorithm>
#include <cctype>
#include <stdexcept>

BaiDoXe::BaiDoXe(int tongSlot) : tongSlot(tongSlot), maVeCount(0) {
    if (this->tongSlot < 0) {
        throw std::invalid_argument("Tong slot phai >= 0");
    }
}

int BaiDoXe::demXeDangGui() const {
    int count = 0;
    for (const auto& ve : danhSachVe) {
        if (ve && ve->isDangGui()) {
            ++count;
        }
    }
    return count;
}

std::string BaiDoXe::chuanHoaSoSanh(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (unsigned char ch : s) {
        if (!std::isspace(ch)) {
            out.push_back(static_cast<char>(std::toupper(ch)));
        }
    }
    return out;
}

int BaiDoXe::soChoTrong() const {
    int trong = tongSlot - demXeDangGui();
    return trong < 0 ? 0 : trong;
}

bool BaiDoXe::kiemTraInvariant() const {
    int dangGui = demXeDangGui();
    return tongSlot >= 0 && dangGui >= 0 && dangGui <= tongSlot;
}

bool BaiDoXe::nhapXe(std::unique_ptr<Xe> xe, const std::string& tgVao) {
    if (!xe || tgVao.empty()) return false;
    if (soChoTrong() <= 0) return false; // Hết chỗ

    // Chỉ kiểm tra trùng với xe ĐANG GỬI (xe đã ra có thể quay lại gửi)
    if (xe->yeuCauBienSo()) {
        std::string bsMoi = chuanHoaSoSanh(xe->getBienSo().getValue());
        if (bsMoi.empty()) return false;

        for (const auto& ve : danhSachVe) {
            if (!ve || !ve->isDangGui() || !ve->getXe()) continue;
            if (ve->getXe()->yeuCauBienSo() &&
                chuanHoaSoSanh(ve->getXe()->getBienSo().getValue()) == bsMoi) {
                return false;
            }
        }
    }

    ++maVeCount;
    std::string maVe = "VE" + std::to_string(maVeCount);
    danhSachVe.push_back(std::make_unique<VeXe>(maVe, std::move(xe), tgVao));
    return true;
}

VeXe* BaiDoXe::timTheoMaVe(const std::string& maVe) {
    for (auto& ve : danhSachVe) {
        if (ve && ve->getMaVe() == maVe) {
            return ve.get();
        }
    }
    return nullptr;
}

const VeXe* BaiDoXe::timTheoMaVe(const std::string& maVe) const {
    for (const auto& ve : danhSachVe) {
        if (ve && ve->getMaVe() == maVe) {
            return ve.get();
        }
    }
    return nullptr;
}

std::vector<VeXe*> BaiDoXe::timTheoBienSo(const std::string& bienSo) {
    std::vector<VeXe*> ketQua;
    std::string target = chuanHoaSoSanh(bienSo);
    for (auto& ve : danhSachVe) {
        if (ve && ve->getXe() &&
            chuanHoaSoSanh(ve->getXe()->getBienSo().getValue()) == target) {
            ketQua.push_back(ve.get());
        }
    }
    return ketQua;
}

bool BaiDoXe::capNhatBienSo(const std::string& maVe, const std::string& bienSoMoi) {
    VeXe* ve = timTheoMaVe(maVe);
    if (!ve || !ve->isDangGui() || !ve->getXe()) return false;
    if (!ve->getXe()->yeuCauBienSo()) return false;

    BienSoXe bsHopLe;
    try {
        bsHopLe.setValue(bienSoMoi);
    } catch (const std::exception&) {
        return false;
    }

    std::string bsChuan = chuanHoaSoSanh(bsHopLe.getValue());
    for (const auto& other : danhSachVe) {
        if (!other || other.get() == ve || !other->isDangGui() || !other->getXe()) continue;
        if (other->getXe()->yeuCauBienSo() &&
            chuanHoaSoSanh(other->getXe()->getBienSo().getValue()) == bsChuan) {
            return false;
        }
    }

    // Dựa trên BienSoXe::getValue() hiện tại là const nên cần setter trên Xe/VeXe để cập nhật sạch
    const_cast<BienSoXe&>(ve->getXe()->getBienSo()).setValue(bsHopLe.getValue());
    return true;
}

bool BaiDoXe::choXeRa(const std::string& maVe, const std::string& tgRa, double soGio) {
    if (tgRa.empty() || soGio < 0.0) return false;
    VeXe* ve = timTheoMaVe(maVe);
    if (!ve || !ve->isDangGui()) return false;
    return ve->checkout(tgRa, soGio);
}

bool BaiDoXe::xoaVe(const std::string& maVe) {
    auto it = std::remove_if(danhSachVe.begin(), danhSachVe.end(),
                             [&](const std::unique_ptr<VeXe>& ve) {
                                 return ve && ve->getMaVe() == maVe;
                             });
    if (it == danhSachVe.end()) return false;
    danhSachVe.erase(it, danhSachVe.end());
    return true;
}

void BaiDoXe::sapXepTheoMaVe() {
    std::sort(danhSachVe.begin(), danhSachVe.end(),
              [](const std::unique_ptr<VeXe>& a, const std::unique_ptr<VeXe>& b) {
                  return a->getMaVe() < b->getMaVe();
              });
}

void BaiDoXe::sapXepTheoLoaiXe() {
    std::sort(danhSachVe.begin(), danhSachVe.end(),
              [](const std::unique_ptr<VeXe>& a, const std::unique_ptr<VeXe>& b) {
                  std::string loaiA = (a && a->getXe()) ? a->getXe()->tenLoai() : "";
                  std::string loaiB = (b && b->getXe()) ? b->getXe()->tenLoai() : "";
                  if (loaiA != loaiB) return loaiA < loaiB;
                  return a->getMaVe() < b->getMaVe();
              });
}

void BaiDoXe::sapXepTheoThoiGianVao() {
    std::sort(danhSachVe.begin(), danhSachVe.end(),
              [](const std::unique_ptr<VeXe>& a, const std::unique_ptr<VeXe>& b) {
                  if (a->getThoiGianVao() != b->getThoiGianVao()) {
                      return a->getThoiGianVao() < b->getThoiGianVao();
                  }
                  return a->getMaVe() < b->getMaVe();
              });
}

std::vector<VeXe*> BaiDoXe::getDanhSachVe() {
    std::vector<VeXe*> ds;
    ds.reserve(danhSachVe.size());
    for (auto& ve : danhSachVe) {
        if (ve) ds.push_back(ve.get());
    }
    return ds;
}

std::vector<const VeXe*> BaiDoXe::getDanhSachVe() const {
    std::vector<const VeXe*> ds;
    ds.reserve(danhSachVe.size());
    for (const auto& ve : danhSachVe) {
        if (ve) ds.push_back(ve.get());
    }
    return ds;
}