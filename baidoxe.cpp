#include "baidoxe.h"

std::string toUpperCase(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
        return static_cast<char>(std::toupper(c));
    });
    return s;
}

static std::string sinhChuoiNgauNhien(int n) {
    static const char charset[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, (int)sizeof(charset) - 2);
    std::string s;
    for (int i = 0; i < n; i++) s += charset[dis(gen)];
    return s;
}

Xe::Xe(const std::string& bs, LoaiXe lx): bienSo(bs), loaiXe(lx) {}

Xe::~Xe() {}

void Xe::inThongTin() const {
    std::cout << "Bien so: " << bienSo.getValue() << std::endl;
    std::cout << "Loai xe: " << loaiXe.getLoai() << std::endl;
}

void Xe::nhapXe() {
    LoaiXe::MyEnum loai;
    while (true) {
        std::cout << "1. Xe dap\n2. Xe may\n3. O to\nChon loai xe: ";
        int chon;
        if (!(std::cin >> chon)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Vui long nhap so!" << std::endl;
            continue;
        }
        if (chon >= 1 && chon <= 3) {
            loai = static_cast<LoaiXe::MyEnum>(chon - 1);
            break;
        }
        std::cout << "Lua chon khong hop le!" << std::endl;
    }

    if (loai == LoaiXe::XE_DAP) {
        bienSo.setValue(sinhChuoiNgauNhien(9));
    } else {
        std::string bs;
        
        while (true) {
            std::cout << "Nhap bien so: ";
            if (!(std::cin >> bs)) exit(1);
            try {
                bs = toUpperCase(bs);
                bienSo.setValue(bs);
                break;
            } catch (const std::invalid_argument&) {
                std::cout << "Bien so khong hop le, nhap lai!" << std::endl;
            }
        }
    }
    loaiXe = LoaiXe(loai);
}

VeXe::VeXe(const std::string& ma, const std::string& bienSo, LoaiXe lx, const std::string& tgVao, const std::string& tgRa) : maVe(ma), xe(bienSo, lx), thoiGianVao(tgVao), thoiGianRa(tgRa) {}

VeXe::~VeXe() {}

void VeXe::getVeXe() const {
    std::cout << "Ma ve: " << maVe << std::endl;
    std::cout << "Thoi gian vao: " << thoiGianVao << std::endl;
    xe.inThongTin();
}

void VeXe::ghiVe(std::FILE* f) const {
    fputs(maVe.c_str(), f);
    fputs(" | ", f);
    fputs(xe.getBienSo().getValue().c_str(), f);
    fputs(" | ", f);
    std::string loaiStr = std::to_string((int)xe.getLoaiXe().getLoai());
    fputs(loaiStr.c_str(), f);
    fputs(" | ", f);
    fputs(thoiGianVao.c_str(), f);
    fputs(" | ", f);
    fputs(thoiGianRa.c_str(), f);
    fputs("\n", f);
}

bool VeXe::inVeXe(const VeXe& ve, const char* path) {
     std::FILE* file = std::fopen(path, "a"); 
    if (file == nullptr) return false;
    ve.ghiVe(file);
    std::fclose(file);
    return true;
}


void menuChinh(BaiDoXe& bai) {
    while (true) {
        std::cout << "\n===== MENU =====\n"
                  << "1. Nhap xe\n"
                  << "2. Lay xe\n"
                  << "3. Kiem tra xe\n"
                  << "0. Thoat\n"
                  << "Chon chuc nang: ";
        int chon;
        if (!(std::cin >> chon)) { 
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Vui long nhap so!" << std::endl;
            continue;
        }

        switch (chon) {
            case 1: {
                Xe xe;
                do {
                    xe.nhapXe();
                    if (bai.trungBienSo(xe.getBienSo().getValue()))
                        std::cout << "Bien so da co xe trong bai, nhap lai!" << std::endl;
                } while (bai.trungBienSo(xe.getBienSo().getValue()));
                if (bai.TaoVeXe(xe.getBienSo().getValue(), xe.getLoaiXe())) {
                    std::cout << "Tao ve thanh cong!" << std::endl;
                    bai.inVeXeVuaTao("ve.txt");
                }
                break;
            }
            case 2: { 
                if (bai.isEmpty()) {
                    std::cout << "Chua co xe trong bai!" << std::endl;
                    break;
                }
                std::string maVe;
                std::cout << "Nhap ma ve can lay: ";
                std::cin >> maVe;
                maVe = toUpperCase(maVe);
                if (bai.xeRa(maVe))
                    bai.luuTatCaVe("ve.txt"); 
                break;
            }
            case 3: {
                if (bai.isEmpty()) {
                    std::cout << "Chua co xe trong bai!" << std::endl;
                    break;
                }
                std::string maVe;
                std::cout << "Nhap ma ve can kiem tra: ";
                std::cin >> maVe;
                maVe = toUpperCase(maVe);
                bai.kiemTraXe(maVe);
                break;
            }
            case 0:
                return;
            default:
                std::cout << "Lua chon khong hop le!" << std::endl;
        }
    }
}
