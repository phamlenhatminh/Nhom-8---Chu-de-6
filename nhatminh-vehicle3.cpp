
#ifndef PHUONGTIEN_H
#define PHUONGTIEN_H

#include <iostream>
#include <string>
#include <memory>

using namespace std;

// =====================================================
// THANH VIEN 1: QUAN LY PHUONG TIEN VA FACTORY
// =====================================================

// Lop cha truu tuong PhuongTien
class PhuongTien {
protected:
    string bienSo;
    string hangXe;

public:
    // Ham khoi tao
    PhuongTien(string bienSo, string hangXe) {
        this->bienSo = bienSo;
        this->hangXe = hangXe;
    }

    // Ham huy ao
    virtual ~PhuongTien() = default;

    // Lay bien so
    string getBienSo() const {
        return bienSo;
    }

    // Lay hang xe
    string getHangXe() const {
        return hangXe;
    }

    // Xac dinh loai phuong tien
    virtual string loaiXe() const = 0;

    // Xac dinh so cho do chiem
    virtual int kichThuocChiem() const = 0;

    // Hien thi thong tin phuong tien
    virtual void hienThiThongTin() const {
        cout << "Loai xe: " << loaiXe() << endl;
        cout << "Bien so: " << bienSo << endl;
        cout << "Hang xe: " << hangXe << endl;
        cout << "So cho chiem: " << kichThuocChiem() << endl;
    }
};


// =====================================================
// LOP XE HAI BANH
// =====================================================

class XeHaiBanh : public PhuongTien {
public:
    XeHaiBanh(string bienSo, string hangXe)
        : PhuongTien(bienSo, hangXe) {
    }

    // Xe hai banh chiem 1 cho do
    int kichThuocChiem() const override {
        return 1;
    }
};


// =====================================================
// LOP XE MAY
// =====================================================

class XeMay : public XeHaiBanh {
public:
    XeMay(string bienSo, string hangXe)
        : XeHaiBanh(bienSo, hangXe) {
    }

    string loaiXe() const override {
        return "Xe may";
    }
};


// =====================================================
// LOP XE DIEN
// =====================================================

class XeDien : public XeMay {
public:
    XeDien(string bienSo, string hangXe)
        : XeMay(bienSo, hangXe) {
    }

    string loaiXe() const override {
        return "Xe dien";
    }
};


// =====================================================
// LOP O TO
// =====================================================

class XeOTo : public PhuongTien {
public:
    XeOTo(string bienSo, string hangXe)
        : PhuongTien(bienSo, hangXe) {
    }

    string loaiXe() const override {
        return "O to";
    }

    // O to chiem 4 cho do
    int kichThuocChiem() const override {
        return 4;
    }
};


// =====================================================
// FACTORY TAO DOI TUONG PHUONG TIEN
// =====================================================

class PhuongTienFactory {
public:
    static unique_ptr<PhuongTien> taoXe(
        int luaChon,
        string bienSo,
        string hangXe
    ) {
        switch (luaChon) {
            case 1:
                return make_unique<XeMay>(bienSo, hangXe);

            case 2:
                return make_unique<XeDien>(bienSo, hangXe);

            case 3:
                return make_unique<XeOTo>(bienSo, hangXe);

            default:
                return nullptr;
        }
    }
};

#endif
