#ifndef BAIDOXE_H
#define BAIDOXE_H

#include <vector>
#include <string>
#include <stdexcept>
#include <utility>

class BienSoXe {
private:
    std::string value;
public:
    explicit BienSoXe(std::string v) { setValue(std::move(v)); }

    void setValue(std::string v) {
        if (v.empty()) throw std::invalid_argument("Bien so rong");
        value = std::move(v);
    }

    const std::string& getValue() const { return value; }
};

class LoaiXe{
    enum MyEnum
    {
        XE_DAP,
        XE_MAY,
        O_TO
    };
};

class Xe {
  private:
      BienSoXe bienSo;
      LoaiXe loaiXe;
  public:
      Xe();
      ~Xe();
};

class BaiDoXe {
  private:
    std::vector<std::string> plates; // mặc định rỗng
    std::vector<int> slots;
  public:
    BaiDoXe(int capacity) : slots(capacity, 0) {} // khởi tạo theo tham số
};

class VeXe{
    private:
        std::string maVe;
        Xe xe;
        std::string thoiGianVao;
        std::string thoiGianRa;
    public:
        VeXe();
        ~VeXe();
};

#endif // BAIDOXE_H