#include "ConsoleMenu.h"

#include <algorithm>
#include <cmath>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {

std::string trimInput(const std::string& value) {
    const std::string spaces = " \t\r\n";
    const std::size_t first = value.find_first_not_of(spaces);
    if (first == std::string::npos) return {};
    const std::size_t last = value.find_last_not_of(spaces);
    return value.substr(first, last - first + 1);
}

// Chuan hoa ma ve theo cung nguyen tac voi dinhDangBS() cua Nguyen:
// bo khoang trang va chuyen chu thuong thanh chu hoa.
// Khong ap dung gioi han ky tu cua bien so cho ma ve.
std::string chuanHoaMaVe(const std::string& value) {
    std::string result;
    result.reserve(value.size());
    for (unsigned char ch : value) {
        if (!std::isspace(ch)) {
            result.push_back(static_cast<char>(std::toupper(ch)));
        }
    }
    return result;
}

bool readInt(const std::string& prompt, int& value) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) return false;
    try {
        std::size_t used = 0;
        const int parsed = std::stoi(line, &used);
        while (used < line.size() && (line[used] == ' ' || line[used] == '\t' || line[used] == '\r')) {
            ++used;
        }
        if (used != line.size()) return false;
        value = parsed;
        return true;
    } catch (...) {
        return false;
    }
}

bool readDouble(const std::string& prompt, double& value) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) return false;
    try {
        std::size_t used = 0;
        const double parsed = std::stod(line, &used);
        while (used < line.size() && (line[used] == ' ' || line[used] == '\t' || line[used] == '\r')) {
            ++used;
        }
        if (used != line.size() || !std::isfinite(parsed)) return false;
        value = parsed;
        return true;
    } catch (...) {
        return false;
    }
}

std::string readText(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return trimInput(value);
}

std::unique_ptr<Xe> taoXe(const std::string& loai, const std::string& bienSo) {
    const std::string type = [&loai]() {
        std::string out;
        for (unsigned char c : loai) {
            if (c != ' ' && c != '\t') {
                out.push_back((c >= 'A' && c <= 'Z')
                                  ? static_cast<char>(c - 'A' + 'a')
                                  : static_cast<char>(c));
            }
        }
        return out;
    }();

    if (type == "xedap") {
        if (bienSo.empty()) return std::make_unique<XeDap>();
        return std::make_unique<XeDap>(BienSoXe(bienSo));
    }
    if (type == "xemay") return std::make_unique<XeMay>(BienSoXe(bienSo));
    if (type == "oto" || type == "xehoi") return std::make_unique<Oto>(BienSoXe(bienSo));
    return nullptr;
}

bool ganBang(double a, double b) {
    const double scale = std::max(1.0, std::max(std::fabs(a), std::fabs(b)));
    return std::fabs(a - b) <= 1e-8 * scale;
}

} // namespace

ConsoleMenu::ConsoleMenu(int tongSlot)
    : baiDoXe(tongSlot), maLuuTruTiepTheo(1) {}

void ConsoleMenu::inMenu() const {
    std::cout << "\n========== BAI GIU XE THONG MINH =========="
              << "\n1. Them xe / tao ve"
              << "\n2. Xem danh sach ve"
              << "\n3. Tim ve theo ma ve hoac bien so"
              << "\n4. Cap nhat bien so"
              << "\n5. Cho xe ra (checkout)"
              << "\n6. Xoa ve"
              << "\n7. Sap xep danh sach"
              << "\n8. Luu du lieu ra TXT/CSV"
              << "\n9. Doc du lieu tu TXT/CSV (thay the danh sach hien tai)"
              << "\n0. Thoat"
              << "\n-------------------------------------------"
              << "\nTong cho: " << baiDoXe.getTongSlot()
              << " | Cho trong: " << baiDoXe.soChoTrong()
              << "\n===========================================\n";
}

void ConsoleMenu::chay() {
    while (true) {
        inMenu();
        int choice = -1;
        if (!readInt("Chon chuc nang: ", choice)) {
            if (!std::cin) break;
            std::cout << "Lua chon khong hop le.\n";
            continue;
        }

        switch (choice) {
        case 1: themVe(); break;
        case 2: xemDanhSach(); break;
        case 3: timVe(); break;
        case 4: capNhatBienSo(); break;
        case 5: choXeRa(); break;
        case 6: xoaVe(); break;
        case 7: sapXep(); break;
        case 8: ghiDuLieu(); break;
        case 9: napDuLieu(); break;
        case 0:
            std::cout << "Da thoat chuong trinh.\n";
            return;
        default:
            std::cout << "Khong co chuc nang nay.\n";
            break;
        }
    }
}

void ConsoleMenu::themVe() {
    std::cout << "Loai xe: 1. Xe dap | 2. Xe may | 3. O to\n";
    int loai = 0;
    if (!readInt("Chon loai xe: ", loai) || loai < 1 || loai > 3) {
        std::cout << "Loai xe khong hop le.\n";
        return;
    }

    std::string bienSo = readText(loai == 1
        ? "Bien so/ma tam (de trong de tu tao ma xe dap): "
        : "Nhap bien so: ");
    const std::string tgVao = readText("Thoi gian vao: ");

    try {
        const std::string tenLoai = (loai == 1) ? "Xe dap" : (loai == 2 ? "Xe may" : "O to");
        std::unique_ptr<Xe> xe = taoXe(tenLoai, bienSo);
        if (!xe) {
            std::cout << "Khong tao duoc doi tuong xe.\n";
            return;
        }
        if (!baiDoXe.nhapXe(std::move(xe), tgVao)) {
            std::cout << "Them xe that bai: co the bai da day hoac bien so dang duoc su dung.\n";
            return;
        }

        const std::vector<VeXe*> ds = baiDoXe.getDanhSachVe();
        if (ds.empty() || ds.back() == nullptr) {
            std::cout << "Da them xe nhung khong lay duoc ma ve.\n";
            return;
        }
        const std::string idNoiBo = ds.back()->getMaVe();
        const std::string idLuuTru = taoMaLuuTruMoi();
        maLuuTruSangNoiBo[idLuuTru] = idNoiBo;
        std::cout << "Them thanh cong. Ma ve: " << idLuuTru
                  << " | Bien so: " << ds.back()->getXe()->getBienSo().getValue() << "\n";
    } catch (const std::exception& ex) {
        std::cout << "Du lieu khong hop le: " << ex.what() << "\n";
    }
}

void ConsoleMenu::xemDanhSach() const {
    const std::vector<const VeXe*> ds = baiDoXe.getDanhSachVe();
    if (ds.empty()) {
        std::cout << "Danh sach ve dang rong.\n";
        return;
    }

    std::cout << std::left << std::setw(12) << "Ma ve"
              << std::setw(14) << "Bien so"
              << std::setw(12) << "Loai xe"
              << std::setw(22) << "Thoi gian vao"
              << std::setw(22) << "Thoi gian ra"
              << std::setw(14) << "Trang thai"
              << "Phi (VND)\n";
    std::cout << std::string(96, '-') << "\n";
    for (const VeXe* ve : ds) {
        if (!ve || !ve->getXe()) continue;
        std::cout << std::left << std::setw(12) << maLuuTru(ve->getMaVe())
                  << std::setw(14) << ve->getXe()->getBienSo().getValue()
                  << std::setw(12) << ve->getXe()->tenLoai()
                  << std::setw(22) << ve->getThoiGianVao()
                  << std::setw(22) << (ve->isDangGui() ? "-" : ve->getThoiGianRa())
                  << std::setw(14) << (ve->isDangGui() ? "Dang gui" : "Da ra")
                  << std::fixed << std::setprecision(2) << ve->getPhiGui() << "\n";
    }
}

void ConsoleMenu::timVe() {
    std::cout << "1. Tim theo ma ve\n2. Tim theo bien so\n";
    int choice = 0;
    if (!readInt("Chon cach tim: ", choice)) {
        std::cout << "Lua chon khong hop le.\n";
        return;
    }
    if (choice == 1) {
        const std::string id = readText("Nhap ma ve: ");
        const std::string internal = maNoiBo(id);
        const VeXe* ve = internal.empty() ? nullptr : baiDoXe.timTheoMaVe(internal);
        if (!ve) {
            std::cout << "Khong tim thay ve.\n";
            return;
        }
        ve->inThongTin();
    } else if (choice == 2) {
        const std::string plate = readText("Nhap bien so/ma tam: ");
        const std::vector<VeXe*> ds = baiDoXe.timTheoBienSo(plate);
        if (ds.empty()) {
            std::cout << "Khong tim thay xe.\n";
            return;
        }
        for (const VeXe* ve : ds) {
            if (ve) {
                std::cout << "Ma ve luu tru: " << maLuuTru(ve->getMaVe()) << "\n";
                ve->inThongTin();
            }
        }
    } else {
        std::cout << "Lua chon khong hop le.\n";
    }
}

void ConsoleMenu::capNhatBienSo() {
    const std::string id = readText("Nhap ma ve: ");
    const std::string plate = readText("Nhap bien so moi: ");
    const std::string internal = maNoiBo(id);
    if (internal.empty()) {
        std::cout << "Khong tim thay ma ve.\n";
        return;
    }
    if (baiDoXe.capNhatBienSo(internal, plate)) {
        std::cout << "Cap nhat bien so thanh cong.\n";
    } else {
        std::cout << "Cap nhat that bai. Kiem tra ve dang gui, loai xe va bien so moi.\n";
    }
}

void ConsoleMenu::choXeRa() {
    const std::string id = readText("Nhap ma ve: ");
    const std::string tgRa = readText("Thoi gian ra: ");
    double soGio = 0.0;
    if (!readDouble("So gio gui: ", soGio) || soGio < 0.0) {
        std::cout << "So gio khong hop le.\n";
        return;
    }
    const std::string internal = maNoiBo(id);
    if (internal.empty()) {
        std::cout << "Khong tim thay ma ve.\n";
        return;
    }
    if (baiDoXe.choXeRa(internal, tgRa, soGio)) {
        const VeXe* ve = baiDoXe.timTheoMaVe(internal);
        std::cout << "Checkout thanh cong. Phi gui: "
                  << (ve ? ve->getPhiGui() : 0.0) << " VND\n";
    } else {
        std::cout << "Checkout that bai. Kiem tra ma ve/trang thai/thoi gian.\n";
    }
}

void ConsoleMenu::xoaVe() {
    const std::string id = readText("Nhap ma ve can xoa: ");
    const std::string internal = maNoiBo(id);
    if (internal.empty() || !baiDoXe.xoaVe(internal)) {
        std::cout << "Khong xoa duoc ve (ma ve khong ton tai).\n";
        return;
    }
    maLuuTruSangNoiBo.erase(chuanHoaMaVe(id));
    std::cout << "Da xoa ve " << chuanHoaMaVe(id) << ".\n";
}

void ConsoleMenu::sapXep() {
    std::cout << "1. Theo ma ve\n2. Theo loai xe\n3. Theo thoi gian vao\n";
    int choice = 0;
    if (!readInt("Chon cach sap xep: ", choice)) {
        std::cout << "Lua chon khong hop le.\n";
        return;
    }
    if (choice == 1) baiDoXe.sapXepTheoMaVe();
    else if (choice == 2) baiDoXe.sapXepTheoLoaiXe();
    else if (choice == 3) baiDoXe.sapXepTheoThoiGianVao();
    else {
        std::cout << "Lua chon khong hop le.\n";
        return;
    }
    std::cout << "Da sap xep.\n";
    xemDanhSach();
}

std::string ConsoleMenu::maNoiBo(const std::string& maLuuTruValue) const {
    // Nguoi dung co the nhap "ve1", "VE 1" hoac " Ve 1 ".
    const std::string maVeChuan = chuanHoaMaVe(maLuuTruValue);
    const auto it = maLuuTruSangNoiBo.find(maVeChuan);
    return it == maLuuTruSangNoiBo.end() ? std::string() : it->second;
}

std::string ConsoleMenu::maLuuTru(const std::string& maNoiBoValue) const {
    for (const auto& item : maLuuTruSangNoiBo) {
        if (item.second == maNoiBoValue) return item.first;
    }
    return maNoiBoValue;
}

std::string ConsoleMenu::taoMaLuuTruMoi() {
    while (true) {
        const std::string candidate = "VE" + std::to_string(maLuuTruTiepTheo++);
        if (maLuuTruSangNoiBo.find(candidate) == maLuuTruSangNoiBo.end()) {
            return candidate;
        }
    }
}

std::vector<BanGhiVe> ConsoleMenu::taoBanGhi() const {
    std::vector<BanGhiVe> result;
    const std::vector<const VeXe*> ds = baiDoXe.getDanhSachVe();
    result.reserve(ds.size());
    for (const VeXe* ve : ds) {
        if (!ve || !ve->getXe()) continue;
        BanGhiVe record;
        record.maVe = maLuuTru(ve->getMaVe());
        record.bienSo = ve->getXe()->getBienSo().getValue();
        record.loaiXe = ve->getXe()->tenLoai();
        record.thoiGianVao = ve->getThoiGianVao();
        record.thoiGianRa = ve->getThoiGianRa();
        record.phiGui = ve->getPhiGui();
        record.dangGui = ve->isDangGui();
        result.push_back(std::move(record));
    }
    return result;
}

bool ConsoleMenu::khoiPhucDuLieu(const std::vector<BanGhiVe>& duLieu,
                                 std::string& loi) {
    BaiDoXe temp(baiDoXe.getTongSlot());
    std::map<std::string, std::string> mapping;

    // Nap cac ve da ra truoc de giai phong slot ngay sau moi lan tao.
    // Sau do moi nap cac xe dang gui; nhu vay khong can slot tam thoi
    // vuot qua suc chua cuoi cung hop le cua bai.
    std::vector<const BanGhiVe*> thuTuNap;
    thuTuNap.reserve(duLieu.size());
    for (const BanGhiVe& record : duLieu) {
        if (!record.dangGui) thuTuNap.push_back(&record);
    }
    for (const BanGhiVe& record : duLieu) {
        if (record.dangGui) thuTuNap.push_back(&record);
    }

    for (const BanGhiVe* recordPtr : thuTuNap) {
        const BanGhiVe& record = *recordPtr;
        try {
            std::unique_ptr<Xe> xe = taoXe(record.loaiXe, record.bienSo);
            if (!xe) {
                loi = "Loai xe khong duoc ho tro tai ve " + record.maVe;
                return false;
            }
            const double phiMotGio = xe->tinhPhi(1.0);
            if (phiMotGio <= 0.0) {
                loi = "Khong the khoi phuc don gia tinh phi cua ve " + record.maVe;
                return false;
            }

            if (!temp.nhapXe(std::move(xe), record.thoiGianVao)) {
                loi = "Khong nap duoc ve " + record.maVe +
                      ": bai day hoac du lieu trung bien so dang gui";
                return false;
            }
            const std::vector<VeXe*> created = temp.getDanhSachVe();
            if (created.empty() || created.back() == nullptr) {
                loi = "Khong tao duoc doi tuong ve khi nap " + record.maVe;
                return false;
            }
            const std::string internalId = created.back()->getMaVe();
            mapping[chuanHoaMaVe(record.maVe)] = internalId;

            if (!record.dangGui) {
                // Khong hard-code don gia theo loai xe: goi tinhPhi() ao de lay
                // muc phi mot gio cua chinh doi tuong xe (da hinh).
                const double soGio = record.phiGui / phiMotGio;
                if (!temp.choXeRa(internalId, record.thoiGianRa, soGio)) {
                    loi = "Khong khoi phuc duoc trang thai da ra cua ve " + record.maVe;
                    return false;
                }
                const VeXe* restored = temp.timTheoMaVe(internalId);
                if (!restored || !ganBang(restored->getPhiGui(), record.phiGui)) {
                    loi = "Phi gui sau khi khoi phuc khong khop tai ve " + record.maVe;
                    return false;
                }
            }
        } catch (const std::exception& ex) {
            loi = "Loi du lieu tai ve " + record.maVe + ": " + ex.what();
            return false;
        }
    }

    if (!temp.kiemTraInvariant()) {
        loi = "Du lieu nap vao lam sai invariant suc chua";
        return false;
    }

    baiDoXe = std::move(temp);
    maLuuTruSangNoiBo.swap(mapping);
    maLuuTruTiepTheo = 1;
    for (const auto& item : maLuuTruSangNoiBo) {
        const std::string& id = item.first;
        if (id.size() > 2 && id.substr(0, 2) == "VE") {
            try {
                const unsigned long long number = std::stoull(id.substr(2));
                if (number >= maLuuTruTiepTheo) maLuuTruTiepTheo = number + 1;
            } catch (...) {
                // Ma ve khong theo mau VE<number> van duoc giu nguyen.
            }
        }
    }
    loi.clear();
    return true;
}

void ConsoleMenu::ghiDuLieu() {
    const std::string path = readText("Duong dan file (.txt hoac .csv): ");
    std::string loi;
    if (!LuuTruFile::ghiFile(path, taoBanGhi(), &loi)) {
        std::cout << "Luu file that bai: " << loi << "\n";
        return;
    }
    std::cout << "Da luu " << baiDoXe.getDanhSachVe().size()
              << " ve vao " << path << ".\n";
}

void ConsoleMenu::napDuLieu() {
    const std::string path = readText("Duong dan file (.txt hoac .csv): ");
    std::vector<BanGhiVe> data;
    std::string loi;
    if (!LuuTruFile::docFile(path, data, &loi)) {
        std::cout << "Doc file that bai: " << loi << "\n";
        return;
    }
    if (!khoiPhucDuLieu(data, loi)) {
        std::cout << "Khong nap duoc du lieu; danh sach hien tai duoc giu nguyen.\n"
                  << "Ly do: " << loi << "\n";
        return;
    }
    std::cout << "Da nap " << data.size() << " ve tu " << path << ".\n";
}
