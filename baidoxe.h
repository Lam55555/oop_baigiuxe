// #ifndef BAIDOXE_H
// #define BAIDOXE_H
// #include <vector>
// #include <utility>
// #include <ctime>
// #include <cstdio>
// #include <algorithm>
// #include <cctype>
// #include <random>
// #include "phuongtien.h"
// #include "vexe.h"

// class BaiDoXe {
//   private:
//     static constexpr int MAX_SLOT = 100; 
//     int maVeCount = 0; 
//     std::vector<VeXe> veXe;
//   public:
//     BaiDoXe() { veXe.reserve(MAX_SLOT); }
//     bool themXe() { 
//         if (isFull()) return false;
    
//         return true;
//     }
//     bool TaoVeXe(const std::string& bienSo, LoaiXe lx) {
//         if (isFull()) {
//             std::cout << "Bai do xe da day" << std::endl;
//             return false;
//         }
//         std::string maVe = "VX" + std::to_string(++maVeCount);
//         // giờ hiện tại của hệ thống cho cả thời gian vào và ra
//         std::time_t now = std::time(nullptr);
//         std::tm* tm = std::localtime(&now);
//         char buf[20];
//         std::strftime(buf, sizeof(buf), "%H:%M:%S %d/%m/%Y", tm);
//         std::string tgHienTai = buf;
//         veXe.emplace_back(maVe, bienSo, lx, tgHienTai, tgHienTai);
//         return true;
//     }
//     bool xeRa(const std::string& maVe) {
//         for (auto it = veXe.begin(); it != veXe.end(); ++it) {
//             if (it->getMaVe() == maVe) {
//                 it->getXe().inThongTin(); 
//                 std::time_t now = std::time(nullptr);
//                 std::tm* tm = std::localtime(&now);
//                 char buf[20];
//                 std::strftime(buf, sizeof(buf), "%H:%M:%S %d/%m/%Y", tm);
//                 it->setThoiGianRa(buf);
//                 std::cout<<"Xe da ra khoi bai do xe"<<std::endl;
//                 veXe.erase(it); 
//                 return true;
//             }
//         }
//         std::cout << "Khong tim thay ve!" << std::endl;
//         return false;
//     }
//     static void lamMoiFile(const char* path) {
//         std::FILE* f = std::fopen(path, "w");
//         if (f) std::fclose(f);
//     }
//     bool inVeXeVuaTao(const char* path) {
//         if (veXe.empty()) return false;
//         return VeXe::inVeXe(veXe.back(), path);
//     }
//     bool luuTatCaVe(const char* path) { 
//         std::FILE* f = std::fopen(path, "w");
//         if (!f) return false;
//         for (const auto& v : veXe) v.ghiVe(f);
//         std::fclose(f);
//         return true;
//     }
//     bool trungBienSo(const std::string& bs) const { 
//         for (const auto& v : veXe) {
//             if (v.getXe().getBienSo().getValue() == bs) return true;
//         }
//         return false;
//     }
//     bool kiemTraXe(const std::string& maVe) const {
//         for (const auto& v : veXe) {
//             if (v.getMaVe() == maVe) {
//                 v.getVeXe();
//                 return true;
//             }
//         }
//         std::cout << "Khong tim thay ve " << maVe << "!" << std::endl;
//         return false;
//     }
//     bool isEmpty() const { return veXe.empty(); }
//     int soChoTrong() const { return MAX_SLOT - (int)veXe.size(); }
//     bool isFull() const { return veXe.size() >= MAX_SLOT; }
// };

// void menuChinh(BaiDoXe& bai);
// #endif // BAIDOXE_H