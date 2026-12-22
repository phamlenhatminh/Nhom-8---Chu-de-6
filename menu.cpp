
#include <iostream>
#include <iomanip>
#include <string>

#include "BaiXe.h"
#include "NhapLieu.h"

using namespace std;

// =====================================================
// NHOM 8 - QUAN LY BAI DO XE
// TOAN BO MENU CUA 5 THANH VIEN
// =====================================================


// =====================================================
// TV1 - MENU SO DO O DO
// =====================================================

void menuSoDo(BaiXe& bai) {
    bai.soDo();
}


// =====================================================
// TV1 - MENU CHINH
// =====================================================

void hienMenu() {
    cout << endl;
    cout << "===== QUAN LY BAI DO XE =====" << endl;
    cout << "1. Xe vao" << endl;
    cout << "2. Xe ra" << endl;
    cout << "3. So do o do" << endl;
    cout << "4. Ve thang" << endl;
    cout << "5. Bang gia" << endl;
    cout << "6. Thong ke" << endl;
    cout << "0. Thoat" << endl;
}


// =====================================================
// TV2 - MENU VE THANG
// =====================================================

void menuThang(BaiXe& bai) {
    int loaiXe = docSo("1. Xe may   2. Xe dien   3. O to: ", 1, 3);
    string bien = docDong("Bien so: ");
    ThoiGian t = docThoiGian("Ngay dang ky ");

    DangKy dk = bai.dangKyThang(loaiXe, bien, t);
    cout << "Ma ve thang: " << dk.ma << ". Da thu " << dk.phi
         << " dong. Han den " << dk.han.toString() << "." << endl;
}


// =====================================================
// TV3 - MENU BANG GIA
// =====================================================

void menuGia(BaiXe& bai) {
    cout << "Bang gia hien tai: " << bai.bangGia() << endl;
    cout << "1. Theo gio: 5000/gio" << endl;
    cout << "2. Theo luot: 10000/luot" << endl;
    cout << "3. Bac thang: gio dau 8000, sau do 3000/gio" << endl;

    int n = docSo("Chon bang gia: ", 1, 3);
    bai.doiBangGia(n);
    cout << "Da doi bang gia: " << bai.bangGia() << endl;
}


// =====================================================
// TV3 - MENU THONG KE
// =====================================================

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


// =====================================================
// TV4 - MENU XE VAO
// =====================================================

void menuVao(BaiXe& bai) {
    int loai = docSo("1. Ve luot   2. Ve thang da dang ky: ", 1, 2);

    if (loai == 1) {
        int loaiXe = docSo("1. Xe may   2. Xe dien   3. O to: ", 1, 3);
        string bien = docDong("Bien so (vi du XM01): ");
        ThoiGian t = docThoiGian("Gio vao ");

        string ma = bai.xeVao(loaiXe, bien, t);
        cout << "Xe vao thanh cong. Ma ve: " << ma << endl;
    }
    else {
        string ma = docDong("Ma ve thang: ");
        string bien = docDong("Bien so: ");
        ThoiGian t = docThoiGian("Gio vao ");

        bai.xeVaoThang(ma, bien, t);
        cout << "Xe vao thanh cong (ve thang)." << endl;
    }
}


// =====================================================
// TV4 - MENU XE RA
// =====================================================

void menuRa(BaiXe& bai) {
    string ma = docDong("Ma ve: ");
    string bien = docDong("Bien so: ");
    ThoiGian t = docThoiGian("Gio ra ");

    KetQuaRa kq = bai.xeRa(ma, bien, t);
    cout << "Da gui " << kq.soPhut << " phut. Phi: " << kq.phi << " dong." << endl;
}
