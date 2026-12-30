#ifndef XE_H
#define XE_H

#include "BienSoXe.h"
#include <algorithm>
#include <iostream>
#include <string>
#include <utility>

class Xe {
    protected:
        BienSoXe bienSo;
    public:
        Xe(BienSoXe bienSo);
        virtual ~Xe() = default;
        const BienSoXe& getBienSo() const { return bienSo; }
        virtual bool yeuCauBienSo() const { return true; }
        virtual std::string tenLoai() const = 0;
        virtual double tinhPhi(double soGio) const = 0;
        void inThongTin() const {
            std::cout << tenLoai() << std::endl;
            std::cout << "Bien so: " << bienSo.getValue() << std::endl;
        }
};

class XeDap : public Xe {
    private:
    static std::string sinhMaTam() {
        static int counter = 0;
        return "BIKE-" + std::to_string(++counter);
    }
    public:
        XeDap() : Xe(BienSoXe(sinhMaTam())) {}
        explicit XeDap(BienSoXe bs) : Xe(std::move(bs)) {}
        bool yeuCauBienSo() const override { return false; }
        std::string tenLoai() const override {return "Xe dap";}
        double tinhPhi(double soGio) const override {
            double gio = std::max(0.0, soGio);
            return gio * 5000.0;
        }
};

class XeMay : public Xe {
    public:
        explicit XeMay(BienSoXe bs) : Xe(std::move(bs)) {}
        std::string tenLoai() const override {return "Xe may";}
        double tinhPhi(double soGio) const override {
            double gio = std::max(0.0, soGio);
            return gio * 10000.0;
        }
};

class Oto : public Xe {
    public:
        explicit Oto(BienSoXe bs) : Xe(std::move(bs)) {}
        std::string tenLoai() const override {return "O to";}
        double tinhPhi(double soGio) const override {
            double gio = std::max(0.0, soGio);
            return gio * 15000.0;
        }
};

#endif // XE_H
