#ifndef CONSOLE_MENU_H
#define CONSOLE_MENU_H

#include "LuuTruFile.h"
#include "baidoxe.h"

#include <map>
#include <string>
#include <vector>

class ConsoleMenu {
public:
    explicit ConsoleMenu(int tongSlot);
    void chay();

private:
    BaiDoXe baiDoXe;

    // Ma ve trong file co the khong lien tuc (vi ve cu da bi xoa).
    // BaiDoXe tu cap ma VE1, VE2... khi nhap, nen menu duy tri bang anh xa
    // ma luu tru <-> ma noi bo ma khong can sua class cua thanh vien khac.
    std::map<std::string, std::string> maLuuTruSangNoiBo;
    unsigned long long maLuuTruTiepTheo;

    void inMenu() const;
    void themVe();
    void xemDanhSach() const;
    void timVe();
    void capNhatBienSo();
    void choXeRa();
    void xoaVe();
    void sapXep();
    void ghiDuLieu();
    void napDuLieu();

    std::string maNoiBo(const std::string& maLuuTru) const;
    std::string maLuuTru(const std::string& maNoiBo) const;
    std::string taoMaLuuTruMoi();
    std::vector<BanGhiVe> taoBanGhi() const;
    bool khoiPhucDuLieu(const std::vector<BanGhiVe>& duLieu,
                        std::string& loi);
};

#endif // CONSOLE_MENU_H
