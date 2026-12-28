#include "kiemtrachotrong.h"
#include <iostream>
#include <limits>
#include <string>

int main() {
    BaiDoXe bai(100, "ve.txt");
    int chon = -1;

    do {
        // Tai lai file de so cho trong tren menu luon cap nhat moi nhat
        bai.taiDuLieuTuFile();
        int daDung = bai.getSoSlotDaDung();
        int conTrong = bai.getSoChoTrong();

        std::cout << "\n========================================\n"
                  << "  HE THONG QUAN LY BAI DO XE\n"
                  << "  Cho trong hien tai: " << conTrong << "/" << bai.getMaxSlot()
                  << " slot (Da dung: " << daDung << ")\n"
                  << "  Nhan them toi da: " << (conTrong / 4) << " o to | "
                  << conTrong << " xe may/xe dap\n"
                  << "========================================\n"
                  << "1. Xem chi tiet trang thai bai xe\n"
                  << "2. Thong ke so xe theo loai\n"
                  << "3. Tai lai du lieu tu ve.txt\n"
                  << "0. Thoat\n"
                  << "Chon chuc nang: ";

        if (!(std::cin >> chon)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Lua chon khong hop le!\n";
            continue;
        }

        switch (chon) {
            case 1:
                bai.hienThiChiTietChoTrong();
                break;
            case 2:
                bai.thongKeTheoLoai();
                break;
            case 3:
                bai.taiDuLieuTuFile();
                std::cout << "Da cap nhat du lieu tu " << bai.getTenFileVe() << "!\n";
                break;
            case 0:
                std::cout << "Tam biet!\n";
                break;
            default:
                std::cout << "Lua chon khong hop le!\n";
        }
    } while (chon != 0);

    return 0;
}