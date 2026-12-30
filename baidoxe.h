#ifndef BAIDOXE_H
#define BAIDOXE_H

#include "VeXe.h"
#include <memory>
#include <string>
#include <vector>

class BaiDoXe {
private:
    int tongSlot;
    int maVeCount;
    std::vector<std::unique_ptr<VeXe>> danhSachVe;

    int demXeDangGui() const;
    static std::string chuanHoaSoSanh(const std::string& s);

public:
    explicit BaiDoXe(int tongSlot);

    // YC1 & Invariant chỗ trống
    int soChoTrong() const;
    bool kiemTraInvariant() const;
    int getTongSlot() const { return tongSlot; }

    // YC2: CRUD & Slot
    bool nhapXe(std::unique_ptr<Xe> xe, const std::string& tgVao);
    VeXe* timTheoMaVe(const std::string& maVe);
    const VeXe* timTheoMaVe(const std::string& maVe) const;
    std::vector<VeXe*> timTheoBienSo(const std::string& bienSo);
    bool capNhatBienSo(const std::string& maVe, const std::string& bienSoMoi);
    bool choXeRa(const std::string& maVe, const std::string& tgRa, double soGio);
    bool xoaVe(const std::string& maVe);

    // Sắp xếp theo mã vé, loại xe, thời gian vào
    void sapXepTheoMaVe();
    void sapXepTheoLoaiXe();
    void sapXepTheoThoiGianVao();

    // Truy xuất danh sách vé (phục vụ BaoCaoThongKe / LichSuGiaoDich / LuuTruFile)
    std::vector<VeXe*> getDanhSachVe();
    std::vector<const VeXe*> getDanhSachVe() const;
};

#endif // BAIDOXE_H