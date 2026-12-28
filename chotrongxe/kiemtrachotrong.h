#ifndef KIEMTRACHOTRONG_H
#define KIEMTRACHOTRONG_H

#include <memory>
#include <string>
#include <vector>

// ============================================================
// YC1: Dong goi & Hop le (Encapsulation & Validation)
// YC3: Ke thua & Da hinh (Inheritance & Polymorphism)
// ============================================================
class PhuongTien {
protected:
    std::string bienSo;

public:
    explicit PhuongTien(const std::string& bienSo);
    virtual ~PhuongTien() = default;

    // Dong goi: getter/setter co kiem tra hop le
    std::string getBienSo() const;
    bool setBienSo(const std::string& bienSo);

    // Da hinh: moi loai xe co so slot, ma loai va ten rieng
    virtual int getSoSlot() const = 0;
    virtual int getMaLoai() const = 0;
    virtual std::string getTenLoai() const = 0;

    // Factory method tao doi tuong tu ma loai (0: Xe dap, 1: Xe may, 2: O to)
    static std::unique_ptr<PhuongTien> taoTheoMaLoai(int maLoai, const std::string& bienSo = "KHONG_BIEN");
};

class XeDap : public PhuongTien {
public:
    explicit XeDap(const std::string& bienSo = "KHONG_BIEN");
    int getSoSlot() const override;
    int getMaLoai() const override;
    std::string getTenLoai() const override;
};

class XeMay : public PhuongTien {
public:
    explicit XeMay(const std::string& bienSo);
    int getSoSlot() const override;
    int getMaLoai() const override;
    std::string getTenLoai() const override;
};

class OTo : public PhuongTien {
public:
    explicit OTo(const std::string& bienSo);
    int getSoSlot() const override;
    int getMaLoai() const override;
    std::string getTenLoai() const override;
};

// ============================================================
// YC2: Quan he giua cac lop (BaiDoXe "chua/quan ly" cac PhuongTien)
// Chuc nang mo rong: Kiem tra & hien thi so cho trong truc tiep tren menu
// ============================================================
class BaiDoXe {
private:
    int maxSlot;
    std::string tenFileVe;
    std::vector<std::unique_ptr<PhuongTien>> danhSachXe;

    static int tinhSlotTheoMaLoai(int maLoai);

public:
    explicit BaiDoXe(int maxSlot = 100, const std::string& tenFileVe = "ve.txt");

    // Dong goi & hop le
    int getMaxSlot() const;
    void setMaxSlot(int maxSlotMoi);
    std::string getTenFileVe() const;

    // Nap du lieu tu file ve.txt
    void taiDuLieuTuFile();

    // Tinh toan cho trong (su dung da hinh getSoSlot())
    int getSoSlotDaDung() const;
    int getSoChoTrong() const;
    bool conChoChoXe(const PhuongTien& xe) const;

    // Thao tac voi bai xe
    bool themXe(std::unique_ptr<PhuongTien> xe);
    void hienThiChiTietChoTrong() const;
    void thongKeTheoLoai() const;
};

#endif // KIEMTRACHOTRONG_H