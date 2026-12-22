#include "PhuongTien.h"

#include <cctype>
#include <stdexcept>

// =====================================================
// TV1 - PHAM LE NHAT MINH
// CAI DAT CAC LOP PHUONG TIEN, FACTORY VA CHO DO
// =====================================================

// PHUONG TIEN

PhuongTien::PhuongTien(const string& bienSo)
    : bienSo(bienSo) {
}

PhuongTien::~PhuongTien() {
}

string PhuongTien::getBienSo() const {
    return bienSo;
}

void PhuongTien::hienThiThongTin() const {
    cout << "Loai xe: " << layTenLoai() << endl;
    cout << "Bien so: " << bienSo << endl;
    cout << "So cho chiem: " << kichThuocChiem() << endl;
}

// XE HAI BANH

XeHaiBanh::XeHaiBanh(const string& bienSo)
    : PhuongTien(bienSo) {
}

int XeHaiBanh::kichThuocChiem() const {
    return 1;
}

string XeHaiBanh::layTenLoai() const {
    return "Xe hai banh";
}

// XE MAY

XeMay::XeMay(const string& bienSo)
    : XeHaiBanh(bienSo) {
}

string XeMay::layTenLoai() const {
    return "Xe may";
}

// XE DIEN

XeDien::XeDien(const string& bienSo)
    : XeMay(bienSo) {
}

string XeDien::layTenLoai() const {
    return "Xe dien";
}

// O TO

XeOTo::XeOTo(const string& bienSo)
    : PhuongTien(bienSo) {
}

int XeOTo::kichThuocChiem() const {
    return 4;
}

string XeOTo::layTenLoai() const {
    return "O to";
}

// FACTORY

string PhuongTienFactory::chuanHoa(string s) {
    for (size_t i = 0; i < s.size(); i++) {
        s[i] = (char)toupper((unsigned char)s[i]);
    }
    return s;
}

bool PhuongTienFactory::bienSoHopLe(const string& bienSo) {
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

unique_ptr<PhuongTien> PhuongTienFactory::tao(
    int loai, string bienSo) {

    bienSo = chuanHoa(bienSo);

    if (!bienSoHopLe(bienSo)) {
        throw invalid_argument(
            "Bien so khong hop le (3-12 ky tu, chi gom chu, so, dau gach)"
        );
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

// CHO DO

ChoDo::ChoDo(int maCho)
    : maCho(maCho) {
}

int ChoDo::getMaCho() const {
    return maCho;
}

string ChoDo::getMaVe() const {
    return maVe;
}

bool ChoDo::conTrong() const {
    return maVe.empty();
}

void ChoDo::datVe(const string& ma) {
    maVe = ma;
}

void ChoDo::giaiPhong() {
    maVe = "";
}
