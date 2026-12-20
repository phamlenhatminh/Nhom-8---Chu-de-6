#ifndef PHUONGTIEN_H
#define PHUONGTIEN_H

#include <iostream>
#include <string>
#include <memory>
using namespace std;

// Lop co so truu tuong
class PhuongTien {
protected:
    string bienSo;

public:
    PhuongTien(string bs) {
        bienSo = bs;
    }

    string getBienSo() const {
        return bienSo;
    }

    virtual int kichThuocChiem() const = 0;

    virtual string getLoaiXe() const = 0;

    virtual void hienThi() const {
        cout << "Bien so: " << bienSo << endl;
        cout << "Loai xe: " << getLoaiXe() << endl;
        cout << "So o chiem: " << kichThuocChiem() << endl;
    }

    virtual ~PhuongTien() {
    }
};

// Lop xe hai banh
class XeHaiBanh : public PhuongTien {
public:
    XeHaiBanh(string bs) : PhuongTien(bs) {
    }

    int kichThuocChiem() const override {
        return 1;
    }

    string getLoaiXe() const override {
        return "Xe hai banh";
    }
};

// Lop xe may
class XeMay : public XeHaiBanh {
public:
    XeMay(string bs) : XeHaiBanh(bs) {
    }

    string getLoaiXe() const override {
        return "Xe may";
    }
};

// Lop xe dien
class XeDien : public XeMay {
public:
    XeDien(string bs) : XeMay(bs) {
    }

    string getLoaiXe() const override {
        return "Xe dien";
    }
};

// Lop o to
class XeOTo : public PhuongTien {
public:
    XeOTo(string bs) : PhuongTien(bs) {
    }

    int kichThuocChiem() const override {
        return 4;
    }

    string getLoaiXe() const override {
        return "O to";
    }
};

// Factory tao phuong tien
class PhuongTienFactory {
public:
    static unique_ptr<PhuongTien> taoPhuongTien(
        int loai, string bienSo
    ) {
        switch (loai) {
            case 1:
                return unique_ptr<PhuongTien>(
                    new XeDien(bienSo)
                );

            case 2:
                return unique_ptr<PhuongTien>(
                    new XeMay(bienSo)
                );

            case 3:
                return unique_ptr<PhuongTien>(
                    new XeOTo(bienSo)
                );

            default:
                return nullptr;
        }
    }
};

#endif
