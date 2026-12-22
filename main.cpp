#include <iostream>
#include <exception>

#include "BaiXe.h"
#include "NhapLieu.h"

using namespace std;

// =====================================================
// KHAI BAO CAC HAM MENU TRONG Menu.cpp
// =====================================================

void menuSoDo(BaiXe& bai);
void hienMenu();

void menuVao(BaiXe& bai);
void menuRa(BaiXe& bai);
void menuThang(BaiXe& bai);
void menuGia(BaiXe& bai);
void menuThongKe(BaiXe& bai);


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
