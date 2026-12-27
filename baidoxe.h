#ifndef BAIDOXE_H
#define BAIDOXE_H

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <utility>
#include <ctime>
#include <cstdio>
#include <algorithm>
#include <cctype>
#include <random>

class BienSoXe {
private:
    std::string value;
public:
    BienSoXe() = default; // cho phép Xe có default ctor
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
    LoaiXe() : loai(XE_MAY) {} // default ctor cho Xe
    LoaiXe(MyEnum l) : loai(l) {}
    MyEnum getLoai() const { return loai; }
};

class Xe {
  private:
      BienSoXe bienSo;
      LoaiXe loaiXe;
  public:
      Xe(const std::string& bs, LoaiXe lx); 
      Xe() = default;
      void inThongTin() const;
      void nhapXe();
      const BienSoXe& getBienSo() const { return bienSo; }
      const LoaiXe& getLoaiXe() const { return loaiXe; }
      ~Xe();
};

class VeXe{
    private:
        std::string maVe;
        Xe xe;
        std::string thoiGianVao;
        std::string thoiGianRa;
    public:
        //1.4 cũ:
        // VeXe(const std::string& ma, const std::string& bienSo, LoaiXe lx, const std::string& tgVao);
        VeXe(const std::string& ma, const std::string& bienSo, LoaiXe lx, const std::string& tgVao, const std::string& tgRa);
        void getVeXe() const;
        const std::string& getMaVe() const { return maVe; }
        const Xe& getXe() const { return xe; }
        void setThoiGianRa(const std::string& tg) { thoiGianRa = tg; }
        const std::string& getThoiGianVao() const { return thoiGianVao; }
        const std::string& getThoiGianRa() const { return thoiGianRa; }
        static bool inVeXe(const VeXe& ve, const char* path);
        void ghiVe(std::FILE* f) const; // ghi 1 dòng vé ra FILE* đang mở
        ~VeXe();
};

class BaiDoXe {
  private:
    static constexpr int MAX_SLOT = 100; // bãi cố định 100 slot
    int maVeCount = 0; // bộ đếm mã vé, không giảm khi xe ra
    std::vector<VeXe> veXe; // mỗi vé tương ứng 1 slot đang đỗ
  public:
    BaiDoXe() { veXe.reserve(MAX_SLOT); }
    bool themXe() { // trả về false nếu bãi đã đầy 100 slot
        if (isFull()) return false;
    
        return true;
    }
    bool TaoVeXe(const std::string& bienSo, LoaiXe lx) {
        if (isFull()) {
            std::cout << "Bai do xe da day" << std::endl;
            return false;
        }
        std::string maVe = "VX" + std::to_string(++maVeCount);
        // giờ hiện tại của hệ thống cho cả thời gian vào và ra
        std::time_t now = std::time(nullptr);
        std::tm* tm = std::localtime(&now);
        char buf[20];
        std::strftime(buf, sizeof(buf), "%H:%M:%S %d/%m/%Y", tm);
        std::string tgHienTai = buf;
        veXe.emplace_back(maVe, bienSo, lx, tgHienTai, tgHienTai);
        return true;
    }
    bool xeRa(const std::string& maVe) {
        for (auto it = veXe.begin(); it != veXe.end(); ++it) {
            if (it->getMaVe() == maVe) {
                it->getXe().inThongTin(); // truy ra xe từ mã vé
                std::time_t now = std::time(nullptr);
                std::tm* tm = std::localtime(&now);
                char buf[20];
                std::strftime(buf, sizeof(buf), "%H:%M:%S %d/%m/%Y", tm);
                it->setThoiGianRa(buf);
                std::cout<<"Xe da ra khoi bai do xe"<<std::endl;
                veXe.erase(it); // giải phóng slot
                return true;
            }
        }
        std::cout << "Khong tim thay ve!" << std::endl;
        return false;
    }
    static void lamMoiFile(const char* path) { // cắt file về rỗng, gọi 1 lần khi khởi động
        std::FILE* f = std::fopen(path, "w");
        if (f) std::fclose(f);
    }
    bool inVeXeVuaTao(const char* path) { // in vé mới nhất ra file
        if (veXe.empty()) return false;
        return VeXe::inVeXe(veXe.back(), path);
    }
    bool luuTatCaVe(const char* path) { // ghi đè toàn bộ vé đang đỗ (sau khi xe ra)
        std::FILE* f = std::fopen(path, "w");
        if (!f) return false;
        for (const auto& v : veXe) v.ghiVe(f);
        std::fclose(f);
        return true;
    }
    bool trungBienSo(const std::string& bs) const { // biển số đã có xe trong bãi?
        for (const auto& v : veXe) {
            if (v.getXe().getBienSo().getValue() == bs) return true;
        }
        return false;
    }
    bool kiemTraXe(const std::string& maVe) const {
        for (const auto& v : veXe) {
            if (v.getMaVe() == maVe) {
                v.getVeXe();
                return true;
            }
        }
        std::cout << "Khong tim thay ve " << maVe << "!" << std::endl;
        return false;
    }
    bool isEmpty() const { return veXe.empty(); }
    int soChoTrong() const { return MAX_SLOT - (int)veXe.size(); }
    bool isFull() const { return veXe.size() >= MAX_SLOT; }
};

void menuChinh(BaiDoXe& bai);
#endif // BAIDOXE_H