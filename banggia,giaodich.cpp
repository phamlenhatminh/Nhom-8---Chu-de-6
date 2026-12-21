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


// =====================================================
// PHAN 3: LOP GIA, DOANH THU, MUC SU DUNG
// =====================================================
class TheoGio : public BangGia {
public:
    long long tinhPhi(int soGio) const override {
        return 5000LL * soGio;
    }

    string layTen() const override {
        return "Theo gio (5000/gio)";
    }
};

class TheoLuot : public BangGia {
public:
    long long tinhPhi(int) const override {
        return 10000;
    }

    string layTen() const override {
        return "Theo luot (10000/luot)";
    }
};

class BacThang : public BangGia {
public:
    // Gio dau 8000, moi gio tiep theo 3000
    long long tinhPhi(int soGio) const override {
        return 8000 + (soGio - 1) * 3000LL;
    }

    string layTen() const override {
        return "Bac thang (gio dau 8000, sau do 3000/gio)";
    }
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
// doi bang gia
void menuGia(BaiXe& bai) {
    cout << "Bang gia hien tai: " << bai.bangGia() << endl;
    cout << "1. Theo gio: 5000/gio" << endl;
    cout << "2. Theo luot: 10000/luot" << endl;
    cout << "3. Bac thang: gio dau 8000, sau do 3000/gio" << endl;

    int n = docSo("Chon bang gia: ", 1, 3);
    bai.doiBangGia(n);
    cout << "Da doi bang gia: " << bai.bangGia() << endl;
}

// thong ke doanh thu va muc su dung theo gio
void menuThongKe(BaiXe& bai) {
    cout << "Thong ke tinh den thoi diem xem (dong ho tien toi moc nay)." << endl;
    ThoiGian t = docThoiGian("Thoi diem xem ");
    bai.datMoc(t);

    long long ngay = t.ngay();
    cout << "Doanh thu ngay " << t.toString().substr(0, 10) << ": "
         << bai.doanhThu(ngay) << " dong." << endl;
    cout << "Muc su dung theo gio:" << endl;

    for (int g = 0; g < 24; g++) {
        double tyLe = 0;
        if (!bai.mucSuDung(ngay, g, tyLe)) {
            break;
        }
        cout << g << " gio: " << fixed << setprecision(1) << tyLe << "%" << endl;
    }
}
