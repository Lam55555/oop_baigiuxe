#ifndef VEXE_H
#define VEXE_H

#include "Xe.h"
#include <memory>
#include <string>

class VeXe {
private:
    std::string maVe;
    std::unique_ptr<Xe> xe;
    std::string thoiGianVao;
    std::string thoiGianRa;
    double phiGui;
    bool dangGui;

public:

    VeXe(std::string maVe, std::unique_ptr<Xe> xe, std::string thoiGianVao);

    const std::string& getMaVe() const { return maVe; }
    const Xe* getXe() const { return xe.get(); }
    const std::string& getThoiGianVao() const { return thoiGianVao; }
    const std::string& getThoiGianRa() const { return thoiGianRa; }
    double getPhiGui() const { return phiGui; }
    bool isDangGui() const { return dangGui; }


    bool checkout(const std::string& tgRa, double soGio);


    bool khopTieuChi(const std::string& tuKhoaMaVe,
                     const std::string& tuKhoaBienSo,
                     const std::string& loaiXe,
                     int trangThai) const;

    // Hiển thị thông tin vé (gọi đa hình xe->inThongTin())
    void inThongTin() const;
};

#endif // VEXE_H