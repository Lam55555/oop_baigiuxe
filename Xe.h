#include "BienSoXe.h"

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