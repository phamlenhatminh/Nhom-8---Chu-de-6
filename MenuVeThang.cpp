#include "MenuVeThang.h"
#include "NhapLieu.h"

#include <iostream>

using namespace std;

// Dang ky ve thang cho phuong tien
void menuVeThang(BaiXe& bai) {
    cout << "\n===== DANG KY VE THANG =====\n";

    // Chon loai phuong tien
    int loaiXe = docSo(
        "1. Xe may\n"
        "2. Xe dien\n"
        "3. O to\n"
        "Chon loai xe: ",
        1, 3
    );

    // Nhap bien so xe
    string bien = docDong("Nhap bien so xe: ");

    // Nhap thoi diem dang ky
    ThoiGian t = docThoiGian("Thoi diem dang ky ");

    // Goi ham dang ky ve thang trong lop BaiXe
    DangKy dk = bai.dangKyThang(loaiXe, bien, t);

    // Hien thi ket qua
    cout << "\n===== DANG KY THANH CONG =====\n";
    cout << "Ma ve: " << dk.ma << endl;
    cout << "Bien so: " << PhuongTienFactory::chuanHoa(bien) << endl;
    cout << "Phi dang ky: " << dk.phi << " dong" << endl;
    cout << "Ngay dang ky: " << t.toString() << endl;
    cout << "Ngay het han: " << dk.han.toString() << endl;

    cout << "==============================\n";
}
