#include <iostream>
#include "BaiXe.h"
#include "NhapLieu.h"

using namespace std;

// =====================================================
// TV1 - PHAM LE NHAT MINH
// MENU SO DO, MENU CHINH VA HAM MAIN
// =====================================================

// Khai bao cac menu do thanh vien khac phu trach
void menuVao(BaiXe& bai);
void menuRa(BaiXe& bai);
void menuThang(BaiXe& bai);
void menuGia(BaiXe& bai);
void menuThongKe(BaiXe& bai);

// =====================================================
// MENU SO DO O DO
// =====================================================

void menuSoDo(BaiXe& bai) {
    bai.soDo();
}

// =====================================================
// MENU CHINH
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
// HAM MAIN
// =====================================================

int main() {
    BaiXe bai;

    while (true) {
        try {
            hienMenu();

            int chon = docSo("Chon: ", 0, 6);

            if (chon == 0) {
                cout << "Tam biet." << endl;
                break;
            }

            switch (chon) {
                case 1:
                    menuVao(bai);
                    break;

                case 2:
                    menuRa(bai);
                    break;

                case 3:
                    menuSoDo(bai);
                    break;

                case 4:
                    menuThang(bai);
                    break;

                case 5:
                    menuGia(bai);
                    break;

                case 6:
                    menuThongKe(bai);
                    break;
            }
        }
        catch (const HetNhap&) {
            cout << endl << "Het dau vao, ket thuc chuong trinh." << endl;
            break;
        }
        catch (const exception& e) {
            cout << "Loi: " << e.what() << endl;
        }
    }

    return 0;
}

