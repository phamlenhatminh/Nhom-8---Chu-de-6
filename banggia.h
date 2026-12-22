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

// Bang gia (TV3) duoc Ve dung de tinh phi
class BangGia {
public:
    virtual ~BangGia() {
    }

    // Phi cho MOT o voi soGio gio da lam tron
    virtual long long tinhPhi(int soGio) const = 0;
    virtual string layTen() const = 0;
};

class TheoGio : public BangGia {
public:
    long long tinhPhi(int soGio) const override;

    string layTen() const override;
};

class TheoLuot : public BangGia {
public:
    long long tinhPhi(int) const override;

    string layTen() const override;
};

class BacThang : public BangGia {
public:
    // Gio dau 8000, moi gio tiep theo 3000
    long long tinhPhi(int soGio) const override;

    string layTen() const override;
};

struct GiaoDich {
    ThoiGian luc;
    long long tien;
};

// Moi lan xe do, giu lai de thong ke sau khi xe da ra
struct LuotDo {
    ThoiGian vao;
    ThoiGian ra;
    int soO;
};

#endif
