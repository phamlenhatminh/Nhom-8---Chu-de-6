
#include <iostream>
#include <string>
#include <ctime>
#include <cmath>
using namespace std;

// ======================================
// LOP CO SO VE
// ======================================

class Ve {
protected:
    string maVe;
    string bienSo;
    time_t thoiGianVao;
    time_t thoiGianRa;
    bool daRa;

public:
    Ve(string maVe, string bienSo) {
        this->maVe = maVe;
        this->bienSo = bienSo;
        thoiGianVao = time(nullptr);
        thoiGianRa = 0;
        daRa = false;
    }

    virtual ~Ve() {
    }

    string getMaVe() const {
        return maVe;
    }

    string getBienSo() const {
        return bienSo;
    }

    time_t getThoiGianVao() const {
        return thoiGianVao;
    }

    time_t getThoiGianRa() const {
        return thoiGianRa;
    }

    bool getDaRa() const {
        return daRa;
    }

    // Cap nhat thoi gian xe ra
    void xeRa() {
        if (!daRa) {
            thoiGianRa = time(nullptr);
            daRa = true;
        }
    }

    // Tinh so gio gui xe
    int tinhSoGioGui() const {
        if (!daRa) {
            return 0;
        }

        double soGiay = difftime(thoiGianRa, thoiGianVao);

        // Lam tron len, toi thieu 1 gio
        return max(1, (int)ceil(soGiay / 3600.0));
    }

    // Phuong thuc ao thuan tuy
    virtual double tinhPhi(const BangGia& bangGia) const = 0;

    virtual string layLoaiVe() const = 0;

    // Hien thi thong tin ve
    virtual void hienThi() const {
        cout << "Ma ve: " << maVe << endl;
        cout << "Bien so: " << bienSo << endl;
        cout << "Loai ve: " << layLoaiVe() << endl;

        cout << "Thoi gian vao: "
             << ctime(&thoiGianVao);

        if (daRa) {
            cout << "Thoi gian ra: "
                 << ctime(&thoiGianRa);

            cout << "So gio gui: "
                 << tinhSoGioGui() << endl;
        }
        else {
            cout << "Trang thai: Xe dang gui" << endl;
        }
    }
};


// ======================================
// LOP VE LUOT
// ======================================

class VeLuot : public Ve {
protected:
    int soOChiem;

public:
    VeLuot(string maVe, string bienSo, int soOChiem)
        : Ve(maVe, bienSo) {

        this->soOChiem = soOChiem;
    }

    int getSoOChiem() const {
        return soOChiem;
    }

    // Tinh phi theo bang gia
    double tinhPhi(const BangGia& bangGia) const override;

    string layLoaiVe() const override {
        return "Ve luot";
    }

    void hienThi() const override {
        Ve::hienThi();

        cout << "So o chiem: "
             << soOChiem << endl;
    }
};


// ======================================
// LOP VE THANG
// ======================================

class VeThang : public VeLuot {
private:
    time_t ngayHetHan;

public:
    VeThang(string maVe, string bienSo,
            int soOChiem, int soNgay = 30)
        : VeLuot(maVe, bienSo, soOChiem) {

        // Thoi han ve tinh tu ngay dang ky
        ngayHetHan = thoiGianVao + soNgay * 24 * 60 * 60;
    }

    time_t getNgayHetHan() const {
        return ngayHetHan;
    }

    // Kiem tra ve con han hay khong
    bool conHan() const {
        return thoiGianVao <= ngayHetHan;
    }

    // Ve thang khong tinh them phi moi lan ra vao
    double tinhPhi(const BangGia& bangGia) const override {
        if (!conHan()) {
            return -1;
        }

        return 0;
    }

    string layLoaiVe() const override {
        return "Ve thang";
    }

    void hienThi() const override {
        VeLuot::hienThi();

        cout << "Ngay het han: "
             << ctime(&ngayHetHan);

        cout << "Tinh trang ve: "
             << (conHan() ? "Con han" : "Het han")
             << endl;
    }
};
