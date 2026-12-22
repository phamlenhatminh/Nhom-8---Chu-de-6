// =====================================================
// Nguyen Ngoc Bao Trang - QUAN LY BAI DO XE
// C++17
// =====================================================

#include <iostream>
#include <string>
#include <memory>
#include <stdexcept>
#include <cctype>
using namespace std;


====================================================



#ifndef BANGGIA_H
#define BANGGIA_H

#include <string>
#include "ThoiGian.h"

using namespace std;

// Lop co so truu tuong
class BangGia {
public:
    virtual ~BangGia();

    virtual long long tinhPhi(int soGio) const = 0;
    virtual string layTen() const = 0;
};

// Tinh phi theo gio
class TheoGio : public BangGia {
public:
    long long tinhPhi(int soGio) const override;
    string layTen() const override;
};

// Tinh phi theo luot
class TheoLuot : public BangGia {
public:
    long long tinhPhi(int soGio) const override;
    string layTen() const override;
};

// Tinh phi theo bac thang
class BacThang : public BangGia {
public:
    long long tinhPhi(int soGio) const override;
    string layTen() const override;
};

// Luu thong tin giao dich
struct GiaoDich {
    ThoiGian luc;
    long long tien;
};

// Luu thong tin moi luot do xe
struct LuotDo {
    ThoiGian vao;
    ThoiGian ra;
    int soO;
};

#endif


