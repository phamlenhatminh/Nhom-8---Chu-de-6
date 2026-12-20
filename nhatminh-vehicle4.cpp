#include <iostream>    // Nhap, xuat du lieu
#include <string>      // Su dung kieu string
#include <memory>      // Su dung unique_ptr
#include <stdexcept>   // Xu ly ngoai le invalid_argument
#include <cctype>      // Su dung toupper(), isalnum()
#include <utility>     // Su dung move()
using namespace std;

// =====================================================
// PHAM LE NHAT MINH: QUAN LY PHUONG TIEN, FACTORY, CHO DO
// =====================================================

// Lop cha truu tuong PhuongTien
class PhuongTien {
protected:
    string bienSo;

public:
    PhuongTien(string bienSo) {
        this->bienSo = bienSo;
    }

    virtual ~PhuongTien() {
    }

    string getBienSo() const {
        return bienSo;
    }

    // So o do ma phuong tien chiem
    virtual int kichThuocChiem() const = 0;

    // Lay ten loai phuong tien
    virtual string layTenLoai() const = 0;

    // Hien thi thong tin phuong tien
    virtual void hienThiThongTin() const {
        cout << "Loai xe: " << layTenLoai() << endl;
        cout << "Bien so: " << bienSo << endl;
        cout << "So cho chiem: " << kichThuocChiem() << endl;
    }
};


// Lop trung gian XeHaiBanh
class XeHaiBanh : public PhuongTien {
public:
    XeHaiBanh(string bienSo) : PhuongTien(bienSo) {
    }

    // Xe hai banh chiem 1 o do
    int kichThuocChiem() const override {
        return 1;
    }

    string layTenLoai() const override {
        return "Xe hai banh";
    }
};


// Lop XeMay
class XeMay : public XeHaiBanh {
public:
    XeMay(string bienSo) : XeHaiBanh(bienSo) {
    }

    string layTenLoai() const override {
        return "Xe may";
    }
};


// Lop XeDien
class XeDien : public XeMay {
public:
    XeDien(string bienSo) : XeMay(bienSo) {
    }

    string layTenLoai() const override {
        return "Xe dien";
    }
};


// Lop XeOTo
class XeOTo : public PhuongTien {
public:
    XeOTo(string bienSo) : PhuongTien(bienSo) {
    }

    // O to chiem 4 o do
    int kichThuocChiem() const override {
        return 4;
    }

    string layTenLoai() const override {
        return "O to";
    }
};


// Factory tao doi tuong phuong tien
class PhuongTienFactory {
public:
    // Chuan hoa bien so thanh chu in hoa
    static string chuanHoa(string bienSo) {
        for (size_t i = 0; i < bienSo.size(); i++) {
            bienSo[i] = (char)toupper((unsigned char)bienSo[i]);
        }

        return bienSo;
    }

    // Kiem tra bien so hop le
    // Bien so co tu 3 den 12 ky tu
    // Chi gom chu cai, chu so va dau gach ngang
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

    // Tao phuong tien theo loai
    // 1: Xe may
    // 2: Xe dien
    // 3: O to
    static unique_ptr<PhuongTien> tao(int loai, string bienSo) {
        bienSo = chuanHoa(bienSo);

        if (!bienSoHopLe(bienSo)) {
            throw invalid_argument("Bien so khong hop le");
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


// Lop ChoDo quan ly tung o do
class ChoDo {
private:
    int maCho;
    string maVe;

public:
    ChoDo(int maCho) {
        this->maCho = maCho;
        maVe = "";
    }

    int getMaCho() const {
        return maCho;
    }

    string getMaVe() const {
        return maVe;
    }

    // Kiem tra cho do con trong hay khong
    bool conTrong() const {
        return maVe.empty();
    }

    // Gan ma ve khi co xe vao
    void datVe(const string& ma) {
        maVe = ma;
    }

    // Giai phong cho do khi xe roi bai
    void giaiPhong() {
        maVe = "";
    }
};
