// Test cases D4: hop le / bien / sai / da hinh cho BaiDoXe - VeXe - Xe
// Build: g++ -std=c++17 test.cpp baidoxe.cpp Vexe.cpp Xe.cpp -o test.exe
#include "baidoxe.h"
#include "Vexe.h"
#include "Xe.h"
#include "Thongkelsgd.h"
#include <cmath>
#include <iostream>
#include <memory>
#include <string>

static int passed = 0, failed = 0;

static void check(bool ok, const std::string& ten, const std::string& ghiChu = "") {
    if (ok) { ++passed; std::cout << "[PASS] " << ten << "\n"; }
    else    { ++failed; std::cout << "[FAIL] " << ten << "  " << ghiChu << "\n"; }
}

static bool ganNhau(double a, double b) { return std::fabs(a - b) < 1e-9; }

static std::unique_ptr<Xe> taoOto(const std::string& bs) {
    return std::make_unique<Oto>(BienSoXe(bs));
}
static std::unique_ptr<Xe> taoXeMay(const std::string& bs) {
    return std::make_unique<XeMay>(BienSoXe(bs));
}
static std::unique_ptr<Xe> taoXeDap(const std::string& bs) {
    return std::make_unique<XeDap>(BienSoXe(bs));
}

int main() {
    // TC1 (hop le + da hinh): Oto gui 2.0h -> phi = 2.0 * 15000 = 30000
    {
        BaiDoXe bai(10);
        check(bai.nhapXe(taoOto("51A-0001"), "08:00"), "TC1 nhapXe Oto thanh cong");
        check(bai.choXeRa("VE1", "10:00", 2.0), "TC1 choXeRa VE1 thanh cong");
        const VeXe* ve = bai.timTheoMaVe("VE1");
        check(ve && !ve->isDangGui() && ganNhau(ve->getPhiGui(), 30000.0),
              "TC1 phi Oto 2h = 30000", ve ? std::to_string(ve->getPhiGui()) : "null");
        check(bai.kiemTraInvariant(), "TC1 invariant dung");
    }

    // TC2 (da hinh): 3 loai xe gui 1h -> 5000 / 10000 / 15000
    {
        BaiDoXe bai(10);
        bai.nhapXe(taoXeDap("XD-01"), "08:00");  // VE1
        bai.nhapXe(taoXeMay("59X1-123"), "08:00"); // VE2
        bai.nhapXe(taoOto("30A-9999"), "08:00");   // VE3
        bai.choXeRa("VE1", "09:00", 1.0);
        bai.choXeRa("VE2", "09:00", 1.0);
        bai.choXeRa("VE3", "09:00", 1.0);
        check(ganNhau(bai.timTheoMaVe("VE1")->getPhiGui(), 5000.0), "TC2 XeDap 1h = 5000");
        check(ganNhau(bai.timTheoMaVe("VE2")->getPhiGui(), 10000.0), "TC2 XeMay 1h = 10000");
        check(ganNhau(bai.timTheoMaVe("VE3")->getPhiGui(), 15000.0), "TC2 Oto 1h = 15000");
    }

    // TC3 (bien - day slot): slot=2, xe thu 3 phai bi tu choi
    {
        BaiDoXe bai(2);
        check(bai.nhapXe(taoOto("51A-0001"), "08:00"), "TC3 xe 1 vao");
        check(bai.nhapXe(taoXeMay("59X1-123"), "08:00"), "TC3 xe 2 vao");
        check(bai.soChoTrong() == 0, "TC3 het cho");
        check(!bai.nhapXe(taoOto("30A-9999"), "08:00"), "TC3 xe 3 bi tu choi (het slot)");
        bai.choXeRa("VE1", "09:00", 1.0); // Giai phong 1 slot
        check(bai.nhapXe(taoOto("30A-9999"), "09:30"), "TC3 xe moi vao duoc sau khi co cho");
    }

    // TC4 (sai - trung bien so dang gui): bien trung (khac hoa/thuong) bi chan;
    //        xe da ra gui lai cung bien -> cho phep
    {
        BaiDoXe bai(10);
        bai.nhapXe(taoOto("51A-0001"), "08:00");   // VE1 dang gui
        check(!bai.nhapXe(taoOto("51a-0001"), "08:05"), "TC4 trung bien (khac case) bi chan");
        check(!bai.nhapXe(taoXeMay(" 51A-0001 "), "08:06"), "TC4 trung bien (co space) bi chan");
        bai.choXeRa("VE1", "09:00", 1.0);
        check(bai.nhapXe(taoOto("51A-0001"), "10:00"), "TC4 xe da ra gui lai cung bien OK");
    }

    // TC5 (bien - xe dap khong check trung): 2 xe dap cung bien deu vao duoc
    {
        BaiDoXe bai(10);
        check(bai.nhapXe(taoXeDap("XD-01"), "08:00"), "TC5 xe dap 1 vao");
        check(bai.nhapXe(taoXeDap("XD-01"), "08:01"), "TC5 xe dap 2 cung bien van vao (yeuCauBienSo=false)");
    }

    // TC6 (sai - checkout): ma ve khong ton tai / checkout lan 2 deu fail
    {
        BaiDoXe bai(10);
        bai.nhapXe(taoOto("51A-0001"), "08:00");
        check(!bai.choXeRa("VE99", "09:00", 1.0), "TC6 ma ve sai bi tu choi");
        check(bai.choXeRa("VE1", "09:00", 1.0), "TC6 checkout lan 1 ok");
        check(!bai.choXeRa("VE1", "10:00", 1.0), "TC6 checkout lan 2 bi chan");
        check(!bai.choXeRa("VE1", "10:00", -1.0), "TC6 soGio am bi chan");
    }

    // TC7 (sai - cap nhat bien so): trung bien xe khac -> false; bien moi -> true; xe dap -> false
    {
        BaiDoXe bai(10);
        bai.nhapXe(taoOto("51A-0001"), "08:00");  // VE1
        bai.nhapXe(taoXeMay("59X1-123"), "08:00"); // VE2
        bai.nhapXe(taoXeDap("XD-01"), "08:00");    // VE3
        check(!bai.capNhatBienSo("VE1", "59X1-123"), "TC7 doi sang bien trung xe khac -> false");
        check(bai.capNhatBienSo("VE1", "30H-4567"), "TC7 doi sang bien moi -> true");
        check(!bai.capNhatBienSo("VE3", "XD-02"), "TC7 xe dap khong yeu cau bien -> false");
        check(!bai.capNhatBienSo("VE99", "30H-9999"), "TC7 ma ve sai -> false");
    }

    // TC8 (sai - validate bien so): ky tu la / qua 10 ky tu / rong -> throw
    {
        bool throwLa = false, throwDai = false, throwRong = false;
        try { BienSoXe bs("51A@1234"); } catch (const std::exception&) { throwLa = true; }
        try { BienSoXe bs("12345678901"); } catch (const std::exception&) { throwDai = true; }
        try { BienSoXe bs("   "); } catch (const std::exception&) { throwRong = true; }
        check(throwLa && throwDai && throwRong, "TC8 BienSoXe tu choi input sai");
        bool okHopLe = true;
        try { BienSoXe bs(" 51a-12345 "); } catch (...) { okHopLe = false; }
        check(okHopLe, "TC8 BienSoXe nhan input hop le (tu chuan hoa)");
    }

    // TC9 (sap xep + loc): sapXepTheoLoaiXe + khopTieuChi theo loai/trang thai
    {
        BaiDoXe bai(10);
        bai.nhapXe(taoOto("30A-1"), "10:00");    // VE1 Oto
        bai.nhapXe(taoXeMay("59X-2"), "08:00");  // VE2 XeMay
        bai.nhapXe(taoXeDap("XD-3"), "09:00");   // VE3 XeDap
        bai.choXeRa("VE2", "09:30", 1.5);

        bai.sapXepTheoLoaiXe();
        auto ds = bai.getDanhSachVe();
        // thu tu loai: "O to" < "Xe dap" < "Xe may" (so sanh chuoi)
        check(ds[0]->getXe()->tenLoai() == "O to" &&
              ds[1]->getXe()->tenLoai() == "Xe dap" &&
              ds[2]->getXe()->tenLoai() == "Xe may",
              "TC9 sapXepTheoLoaiXe dung thu tu");

        const VeXe* veOto = bai.timTheoMaVe("VE1");
        check(veOto->khopTieuChi("", "", "O to", 1), "TC9 khopTieuChi loc loai Oto + dang gui");
        check(!veOto->khopTieuChi("", "", "O to", 0), "TC9 khopTieuChi loai trang thai da ra");
        check(bai.timTheoMaVe("VE2")->khopTieuChi("", "59x", "", 0), "TC9 khopTieuChi loc bien so + da ra");
        check(bai.timTheoBienSo("XD-3").size() == 1, "TC9 timTheoBienSo tim thay xe dap");
    }

    // TC10 (xoa + ticket count): xoaVe xoa dung 1 ve, xoa lai fail
    {
        BaiDoXe bai(10);
        bai.nhapXe(taoOto("51A-0001"), "08:00");
        bai.nhapXe(taoXeMay("59X1-123"), "08:00");
        check(bai.getDanhSachVe().size() == 2, "TC10 co 2 ve");
        check(bai.xoaVe("VE1"), "TC10 xoa VE1 ok");
        check(!bai.xoaVe("VE1"), "TC10 xoa lai VE1 fail");
        check(bai.getDanhSachVe().size() == 1, "TC10 con 1 ve");
        check(bai.kiemTraInvariant(), "TC10 invariant sau xoa");
    }

    std::cout << "\n===== KET QUA: " << passed << " PASS, " << failed << " FAIL =====\n";
    return failed == 0 ? 0 : 1;
}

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
