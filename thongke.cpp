
#include "MenuGiaThongKe.h"
#include "BaiXe.h"
#include "NhapLieu.h"

#include <iostream>
#include <iomanip>

using namespace std;

// TV3: doi bang gia
void menuGia(BaiXe& bai) {
    cout << "Bang gia hien tai: " << bai.bangGia() << endl;
    cout << "1. Theo gio: 5000/gio" << endl;
    cout << "2. Theo luot: 10000/luot" << endl;
    cout << "3. Bac thang: gio dau 8000, sau do 3000/gio" << endl;

    int n = docSo("Chon bang gia: ", 1, 3);
    bai.doiBangGia(n);
    cout << "Da doi bang gia: " << bai.bangGia() << endl;
}

// TV3: thong ke doanh thu va muc su dung theo gio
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
