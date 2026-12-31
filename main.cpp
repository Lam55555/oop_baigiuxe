#include "ConsoleMenu.h"

#include <iostream>
#include <limits>

int main() {
    std::cout << "BAI GIU XE THONG MINH\n";
    std::cout << "Nhap suc chua toi da cua bai xe: ";

    int sucChua = 0;
    if (!(std::cin >> sucChua) || sucChua < 0) {
        std::cerr << "Suc chua phai la so nguyen >= 0.\n";
        return 1;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    try {
        ConsoleMenu menu(sucChua);
        menu.chay();
    } catch (const std::exception& ex) {
        std::cerr << "Khong the khoi dong chuong trinh: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
