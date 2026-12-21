// =====================================================
// NHOM 8 - CHU DE 6: QUAN LY BAI DO XE (C++17)
// Bien dich: g++ -std=c++17 -Wall -o parking baidoxebt.cpp
// Dong ho trong chuong trinh la do nguoi dung nhap (YYYY-MM-DD HH:MM),
// cac giao dich phai nhap theo thu tu thoi gian.
// =====================================================

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>
#include <cctype>
#include <cstdlib>
#include <cerrno>
#include <utility>
using namespace std;

// Cac gia tri gia dinh vi de khong quy dinh cu the
const int SO_O = 20;                     // suc chua mac dinh (o)
const int MOT_NGAY = 24 * 60;            // don vi thoi gian la phut
const int HAN_VE = 30 * MOT_NGAY;        // ve thang co han 30 ngay
const long long GIA_THANG = 150000;      // dong / o / 30 ngay

// =====================================================
// PHAM LE NHAT MINH: PHUONG TIEN, FACTORY, CHO DO
// =====================================================

class PhuongTien {
protected:
    string bienSo;

public:
    PhuongTien(const string& bienSo) : bienSo(bienSo) {
    }

    virtual ~PhuongTien() {
    }

    string getBienSo() const {
        return bienSo;
    }

    virtual int kichThuocChiem() const = 0;

    virtual string layTenLoai() const = 0;

    virtual void hienThiThongTin() const {
        cout << "Loai xe: " << layTenLoai() << endl;
        cout << "Bien so: " << bienSo << endl;
        cout << "So cho chiem: " << kichThuocChiem() << endl;
    }
};

class XeHaiBanh : public PhuongTien {
public:
    XeHaiBanh(const string& bienSo) : PhuongTien(bienSo) {
    }

    int kichThuocChiem() const override {
        return 1;
    }

    string layTenLoai() const override {
        return "Xe hai banh";
    }
};

class XeMay : public XeHaiBanh {
public:
    XeMay(const string& bienSo) : XeHaiBanh(bienSo) {
    }

    string layTenLoai() const override {
        return "Xe may";
    }
};

class XeDien : public XeMay {
public:
    XeDien(const string& bienSo) : XeMay(bienSo) {
    }

    string layTenLoai() const override {
        return "Xe dien";
    }
};

class XeOTo : public PhuongTien {
public:
    XeOTo(const string& bienSo) : PhuongTien(bienSo) {
    }

    int kichThuocChiem() const override {
        return 4;
    }

    string layTenLoai() const override {
        return "O to";
    }
};

// Factory tao xe tu loai (1 xe may, 2 xe dien, 3 o to) va bien so
class PhuongTienFactory {
public:
    // Viet hoa de "xm01" va "XM01" la cung mot xe
    static string chuanHoa(string s) {
        for (size_t i = 0; i < s.size(); i++) {
            s[i] = (char)toupper((unsigned char)s[i]);
        }
        return s;
    }

    // Bien so gia hop le: 3-12 ky tu, chi gom chu, so va dau gach
    static bool bienSoHopLe(const string& bienSo) {
        if (bienSo.size() < 3 || bienSo.size() > 12) {
            return false;
        }
        for (size_t i = 0; i < bienSo.size(); i++) {
            char c = bienSo[i];
            if (!isalnum((unsigned char)c) && c != '-') {
                return false;
            }
        }
        return true;
    }

    static unique_ptr<PhuongTien> tao(int loai, string bienSo) {
        bienSo = chuanHoa(bienSo);

        if (!bienSoHopLe(bienSo)) {
            throw invalid_argument("Bien so khong hop le (3-12 ky tu, chi gom chu, so, dau gach)");
        }

        if (loai == 1) {
            return unique_ptr<PhuongTien>(new XeMay(bienSo));
        }
        if (loai == 2) {
            return unique_ptr<PhuongTien>(new XeDien(bienSo));
        }
        if (loai == 3) {
            return unique_ptr<PhuongTien>(new XeOTo(bienSo));
        }

        throw invalid_argument("Loai xe khong hop le");
    }
};

// Mot o do: rong thi maVe la chuoi rong
class ChoDo {
private:
    int maCho;
    string maVe;

public:
    ChoDo(int maCho) : maCho(maCho) {
    }

    int getMaCho() const {
        return maCho;
    }

    string getMaVe() const {
        return maVe;
    }

    bool conTrong() const {
        return maVe.empty();
    }

    void datVe(const string& ma) {
        maVe = ma;
    }

    void giaiPhong() {
        maVe = "";
    }
};
// =====================================================
// MENU CHINH VA MAIN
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
            case 1: menuVao(bai); break;
            case 2: menuRa(bai); break;
            case 3: menuSoDo(bai); break;
            case 4: menuThang(bai); break;
            case 5: menuGia(bai); break;
            case 6: menuThongKe(bai); break;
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
