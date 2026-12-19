
#include <iostream>
#include <string>
#include <memory>
using namespace std;

// ======================================
// LOP CO SO PHUONG TIEN
// ======================================

class PhuongTien {
protected:
    string bienSo;

public:
    PhuongTien(string bienSo) {
        this->bienSo = bienSo;
    }

    virtual ~PhuongTien() {
    }

    string getBienSo() const {
        return bienSo;
    }

    virtual int kichThuocChiem() const = 0;

    virtual string layTenLoai() const = 0;

    virtual void hienThiThongTin() const {
        cout << "Loai xe: " << layTenLoai() << endl;
        cout << "Bien so: " << bienSo << endl;
        cout << "So cho chiem: " << kichThuocChiem() << endl;
    }
};

// ======================================
// LOP XE HAI BANH
// ======================================

class XeHaiBanh : public PhuongTien {
public:
    XeHaiBanh(string bienSo) : PhuongTien(bienSo) {
    }

    int kichThuocChiem() const override {
        return 1;
    }

    string layTenLoai() const override {
        return "Xe hai banh";
    }
};

// ======================================
// LOP XE MAY
// ======================================

class XeMay : public XeHaiBanh {
public:
    XeMay(string bienSo) : XeHaiBanh(bienSo) {
    }

    string layTenLoai() const override {
        return "Xe may";
    }
};

// ======================================
// LOP XE DIEN
// ======================================

class XeDien : public XeMay {
public:
    XeDien(string bienSo) : XeMay(bienSo) {
    }

    string layTenLoai() const override {
        return "Xe dien";
    }
};

// ======================================
// LOP O TO
// ======================================

class XeOTo : public PhuongTien {
public:
    XeOTo(string bienSo) : PhuongTien(bienSo) {
    }

    int kichThuocChiem() const override {
        return 4;
    }

    string layTenLoai() const override {
        return "O to";
    }
};

// ======================================
// FACTORY TAO PHUONG TIEN
// ======================================

class PhuongTienFactory {
public:
    static unique_ptr<PhuongTien> taoPhuongTien(
        string loaiXe, string bienSo
    ) {
        if (loaiXe == "XeMay") {
            return make_unique<XeMay>(bienSo);
        }
        else if (loaiXe == "XeDien") {
            return make_unique<XeDien>(bienSo);
        }
        else if (loaiXe == "XeOTo") {
            return make_unique<XeOTo>(bienSo);
        }

        return nullptr;
    }
};

// ======================================
// HAM MAIN KIEM TRA
// ======================================

int main() {
    unique_ptr<PhuongTien> xe1 =
        PhuongTienFactory::taoPhuongTien("XeMay", "19A1-12345");

    unique_ptr<PhuongTien> xe2 =
        PhuongTienFactory::taoPhuongTien("XeDien", "19B1-67890");

    unique_ptr<PhuongTien> xe3 =
        PhuongTienFactory::taoPhuongTien("XeOTo", "19A-12345");

    if (xe1 != nullptr) {
        xe1->hienThiThongTin();
    }

    cout << endl;

    if (xe2 != nullptr) {
        xe2->hienThiThongTin();
    }

    cout << endl;

    if (xe3 != nullptr) {
        xe3->hienThiThongTin();
    }

    return 0;
}
