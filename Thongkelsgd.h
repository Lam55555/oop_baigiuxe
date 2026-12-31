#ifndef baoCaoThongKeLSGD_H
#define baoCaoThongKeLSGD_H

#include "Vexe.h"
#include <vector>
#include <map>

typedef std::vector<const VeXe*> docVeXe;
typedef std::map<std::string, int> Map;

class baoCaoThongKe
{
    private:
        double tong;
        Map ketqua;
    public:
        double tongDoanhThu(docVeXe& ds, double tong);
        Map soLuongDangGuiTheoLoai(const docVeXe& ds, Map ketqua);
};

class lichSuGiaoDich
{
    private:
        docVeXe lichsu;
    public:
        docVeXe layLichSuDaRa(const docVeXe& ds, docVeXe lichsu);
};

#endif // BAIDOXE_H