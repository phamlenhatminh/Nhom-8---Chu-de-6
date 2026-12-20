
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
    PhuongTien(string bienSo, string hangXe) {
        this->bienSo = bienSo;
        this->hangXe = hangXe;
    }

    virtual ~PhuongTien() = default;

    string getBienSo() const {
        return bienSo;
    }

    // Ham ao thuan tuy mo ta loai xe
    virtual string loaiXe() const = 0;

    // Ham ao thuan tuy xac dinh so cho chiem
    virtual int kichThuocChiem() const = 0;

    // Hien thi thong tin phuong tien
    virtual void hienThiThongTin() const {
        cout << "Loai xe: " << loaiXe() << endl;
        cout << "Bien so: " << bienSo << endl;
        cout << "Hang xe: " << hangXe << endl;
        cout << "So cho chiem: " << kichThuocChiem() << endl;
    }
};


// Lop XeHaiBanh ke thua PhuongTien
class XeHaiBanh : public PhuongTien {
public:
    XeHaiBanh(string bienSo, string hangXe)
        : PhuongTien(bienSo, hangXe) {
    }

    int kichThuocChiem() const override {
        return 1;
    }
};


// Lop XeMay ke thua XeHaiBanh
class XeMay : public XeHaiBanh {
public:
    XeMay(string bienSo, string hangXe)
        : XeHaiBanh(bienSo, hangXe) {
    }

    string loaiXe() const override {
        return "Xe may";
    }
};


// Lop XeDien ke thua XeMay
class XeDien : public XeMay {
public:
    XeDien(string bienSo, string hangXe)
        : XeMay(bienSo, hangXe) {
    }

    string loaiXe() const override {
        return "Xe dien";
    }
};


// Lop XeOTo ke thua truc tiep PhuongTien
class XeOTo : public PhuongTien {
public:
    XeOTo(string bienSo, string hangXe)
        : PhuongTien(bienSo, hangXe) {
    }

    string loaiXe() const override {
        return "O to";
    }

    int kichThuocChiem() const override {
        return 4;
    }
};


// Factory tao doi tuong phuong tien
class PhuongTienFactory {
public:
    static unique_ptr<PhuongTien> taoXe(
        int luaChon,
        string bienSo,
        string hangXe
    ) {
        if (luaChon == 1) {
            return make_unique<XeMay>(bienSo, hangXe);
        }

        if (luaChon == 2) {
            return make_unique<XeDien>(bienSo, hangXe);
        }

        if (luaChon == 3) {
            return make_unique<XeOTo>(bienSo, hangXe);
        }

        return nullptr;
    }
};
