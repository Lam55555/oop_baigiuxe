#ifndef BAIDOXE_H
#define BAIDOXE_H

#include <vector>
#include <string>
#include <stdexcept>
#include <utility>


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
    //   BienSoXe bienSo;
      LoaiXe loaiXe;
  public:
      Xe();
      ~Xe();
};

#endif // BAIDOXE_H