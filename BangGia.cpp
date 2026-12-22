
#include "BangGia.h"

long long TheoGio::tinhPhi(int soGio) const {
    return 5000LL * soGio;
}

string TheoGio::layTen() const {
    return "Theo gio (5000/gio)";
}

long long TheoLuot::tinhPhi(int) const {
    return 10000;
}

string TheoLuot::layTen() const {
    return "Theo luot (10000/luot)";
}

long long BacThang::tinhPhi(int soGio) const {
    return 8000 + (soGio - 1) * 3000LL;
}

string BacThang::layTen() const {
    return "Bac thang (gio dau 8000, sau do 3000/gio)";
}
