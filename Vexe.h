#include "Xe.h"

class VeXe{
    private:
        std::string maVe;
        Xe xe;
        std::string thoiGianVao;
        std::string thoiGianRa;
    public:
        VeXe(const std::string& ma, const std::string& bienSo, LoaiXe lx, const std::string& tgVao, const std::string& tgRa);
        void getVeXe() const;
        const std::string& getMaVe() const { return maVe; }
        const Xe& getXe() const { return xe; }
        void setThoiGianRa(const std::string& tg) { thoiGianRa = tg; }
        const std::string& getThoiGianVao() const { return thoiGianVao; }
        const std::string& getThoiGianRa() const { return thoiGianRa; }
        static bool inVeXe(const VeXe& ve, const char* path);
        void ghiVe(std::FILE* f) const;
        ~VeXe();
};