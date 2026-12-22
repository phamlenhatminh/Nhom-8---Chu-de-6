
#include "BangGia.h"

// Ham huy lop BangGia
BangGia::~BangGia() {
}

// Tinh phi theo gio
long long TheoGio::tinhPhi(int soGio) const {
    return 5000LL * soGio;
}

string TheoGio::layTen() const {
    return "Theo gio (5000/gio)";
}

// Tinh phi theo luot
long long TheoLuot::tinhPhi(int soGio) const {
    return 10000;
}

string TheoLuot::layTen() const {
    return "Theo luot (10000/luot)";
}

// Tinh phi theo bac thang
long long BacThang::tinhPhi(int soGio) const {
    return 8000 + (soGio - 1) * 3000LL;
}

string BacThang::layTen() const {
    return "Bac thang (gio dau 8000, sau do 3000/gio)";
}
