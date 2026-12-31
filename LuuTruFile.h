#ifndef LUU_TRU_FILE_H
#define LUU_TRU_FILE_H

#include <string>
#include <vector>

// Ban ghi trung gian de doc/ghi file. Lop nay chi xu ly du lieu va file,
// khong tinh phi, khong kiem tra trung bien so va khong quan ly BaiDoXe.
struct BanGhiVe {
    std::string maVe;
    std::string bienSo;
    std::string loaiXe;
    std::string thoiGianVao;
    std::string thoiGianRa;
    double phiGui = 0.0;
    bool dangGui = true;
};

class LuuTruFile {
public:
    // Ho tro duoi .csv (phan cach ',') va .txt (phan cach '|').
    // File co dong tieu de; doc thanh cong moi thay the du lieu dau ra.
    static bool docFile(const std::string& duongDan,
                        std::vector<BanGhiVe>& ketQua,
                        std::string* loi = nullptr);

    static bool ghiFile(const std::string& duongDan,
                        const std::vector<BanGhiVe>& duLieu,
                        std::string* loi = nullptr);

    static bool dinhDangHoTro(const std::string& duongDan);
};

#endif // LUU_TRU_FILE_H
