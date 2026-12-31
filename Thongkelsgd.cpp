#include "Thongkelsgd.h"
#include <iostream>

double baoCaoThongKe::tongDoanhThu(docVeXe& ds, double tong)
{
    for(const VeXe* ve : ds)
    {
        if(ve && !ve->isDangGui())
        {
            tong += ve->isDangGui();
        }
    }
    return tong;
}

Map baoCaoThongKe::soLuongDangGuiTheoLoai(const docVeXe& ds, Map ketqua)
{
    for (const VeXe* ve : ds)
    {
        if(!ve || !ve->isDangGui() || !ve->getXe()) continue;
        ketqua[ve->getXe()->tenLoai()]++;
    }
    return ketqua;
}

docVeXe lichSuGiaoDich::layLichSuDaRa(const docVeXe& ds, docVeXe lichsu)
{
    lichsu.reserve(ds.size());
    for (const VeXe* ve : ds)
    {
        if(ve && !ve->isDangGui())
        {
            lichsu.push_back(ve);
        }
    }
    std::sort(lichsu.begin(), lichsu.end(), [](const VeXe* a, const VeXe* b) {
        if(a->getThoiGianVao() != b->getThoiGianVao())
        {
            return a->getThoiGianVao() < b->getThoiGianVao(); 
        }
        return a->getMaVe() < b->getMaVe();
    });
    return lichsu;
}