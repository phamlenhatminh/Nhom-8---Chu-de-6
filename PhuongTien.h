#ifndef PHUONGTIEN_H
#define PHUONGTIEN_H

#include <iostream>
#include <string>
#include <memory>
using namespace std;

// =====================================================
// TV1 - PHAM LE NHAT MINH
// QUAN LY PHUONG TIEN, FACTORY VA CHO DO
// =====================================================

const int SO_O = 20;

// Lop cha truu tuong PhuongTien
class PhuongTien {
protected:
    string bienSo;

public:
    PhuongTien(const string& bienSo);
    virtual ~PhuongTien();

    string getBienSo() const;

    virtual int kichThuocChiem() const = 0;
    virtual string layTenLoai() const = 0;
    virtual void hienThiThongTin() const;
};

// Lop XeHaiBanh ke thua PhuongTien
class XeHaiBanh : public PhuongTien {
public:
    XeHaiBanh(const string& bienSo);

    int kichThuocChiem() const override;
    string layTenLoai() const override;
};

// Lop XeMay ke thua XeHaiBanh
class XeMay : public XeHaiBanh {
public:
    XeMay(const string& bienSo);

    string layTenLoai() const override;
};

// Lop XeDien ke thua XeMay
class XeDien : public XeMay {
public:
    XeDien(const string& bienSo);

    string layTenLoai() const override;
};

// Lop XeOTo ke thua PhuongTien
class XeOTo : public PhuongTien {
public:
    XeOTo(const string& bienSo);

    int kichThuocChiem() const override;
    string layTenLoai() const override;
};

// Factory tao phuong tien
class PhuongTienFactory {
public:
    static string chuanHoa(string s);
    static bool bienSoHopLe(const string& bienSo);
    static unique_ptr<PhuongTien> tao(int loai, string bienSo);
};

// Mot o do trong bai
class ChoDo {
private:
    int maCho;
    string maVe;

public:
    ChoDo(int maCho);

    int getMaCho() const;
    string getMaVe() const;
    bool conTrong() const;

    void datVe(const string& ma);
    void giaiPhong();
};

#endif
