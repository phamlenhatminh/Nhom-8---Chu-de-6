// ======================================================================
// THANH VIEN 2: QUAN LY VE GUI XE
// Gom: LoiNghiepVu, ThoiGian, Ve (truu tuong) -> VeLuot -> VeThang, QuanLyVe
// File nay khong co main: include vao chuong trinh chinh khi ghep code.
// ======================================================================
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <stdexcept>
#include <ctime>
#include <iomanip>
#include <sstream>
using namespace std;

// ======================================
// LOI NGHIEP VU (bao loi ro rang, chuong trinh quay lai menu)
// ======================================

class LoiNghiepVu : public runtime_error {
public:
    LoiNghiepVu(const string& thongDiep) : runtime_error(thongDiep) {
    }
};

// ======================================
// LOP THOI GIAN (nap chong operator-, operator<, ...)
// ======================================

class ThoiGian {
private:
    int ngay, thang, nam, gio, phut;

    static bool laNamNhuan(int n) {
        return (n % 4 == 0 && n % 100 != 0) || (n % 400 == 0);
    }

    static int soNgayTrongThang(int t, int n) {
        static const int ngayCuaThang[] = {31, 28, 31, 30, 31, 30,
                                           31, 31, 30, 31, 30, 31};
        if (t == 2 && laNamNhuan(n)) return 29;
        return ngayCuaThang[t - 1];
    }

    // So ngay ke tu 01/01/1970 (thuat toan days_from_civil)
    static long long soNgayTuMoc(int y, int m, int d) {
        y -= (m <= 2) ? 1 : 0;
        long long era = (y >= 0 ? y : y - 399) / 400;
        long long yoe = y - era * 400;
        long long doy = (153LL * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
        long long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
        return era * 146097 + doe - 719468;
    }

    // Doi nguoc: so ngay -> ngay/thang/nam (civil_from_days)
    static void ngayTuSoNgay(long long z, int& y, int& m, int& d) {
        z += 719468;
        long long era = (z >= 0 ? z : z - 146096) / 146097;
        long long doe = z - era * 146097;
        long long yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
        long long doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
        long long mp = (5 * doy + 2) / 153;
        d = (int)(doy - (153 * mp + 2) / 5 + 1);
        m = (int)(mp < 10 ? mp + 3 : mp - 9);
        y = (int)(yoe + era * 400 + (m <= 2 ? 1 : 0));
    }

    long long tongSoPhut() const {
        return soNgayTuMoc(nam, thang, ngay) * 1440LL + gio * 60 + phut;
    }

public:
    ThoiGian(int ngay = 1, int thang = 1, int nam = 2026,
             int gio = 0, int phut = 0)
        : ngay(ngay), thang(thang), nam(nam), gio(gio), phut(phut) {
        if (thang < 1 || thang > 12 || nam < 1970 ||
            ngay < 1 || ngay > soNgayTrongThang(thang, nam) ||
            gio < 0 || gio > 23 || phut < 0 || phut > 59) {
            throw invalid_argument("Ngay gio khong hop le");
        }
    }

    // Lay gio he thong
    static ThoiGian bayGio() {
        time_t t = time(nullptr);
        tm* lt = localtime(&t);
        return ThoiGian(lt->tm_mday, lt->tm_mon + 1, lt->tm_year + 1900,
                        lt->tm_hour, lt->tm_min);
    }

    int getNgay() const { return ngay; }
    int getThang() const { return thang; }
    int getNam() const { return nam; }
    int getGio() const { return gio; }
    int getPhut() const { return phut; }

    ThoiGian themPhut(long long soPhut) const {
        long long tong = tongSoPhut() + soPhut;
        long long soNgay = tong / 1440;
        long long du = tong % 1440;
        if (du < 0) {
            du += 1440;
            soNgay--;
        }
        int y, m, d;
        ngayTuSoNgay(soNgay, y, m, d);
        return ThoiGian(d, m, y, (int)(du / 60), (int)(du % 60));
    }

    ThoiGian themNgay(int soNgay) const {
        return themPhut(soNgay * 1440LL);
    }

    // Khoang cach giua hai thoi diem, tinh bang phut
    long long operator-(const ThoiGian& other) const {
        return tongSoPhut() - other.tongSoPhut();
    }

    bool operator<(const ThoiGian& other) const {
        return tongSoPhut() < other.tongSoPhut();
    }
    bool operator>(const ThoiGian& other) const { return other < *this; }
    bool operator<=(const ThoiGian& other) const { return !(other < *this); }
    bool operator>=(const ThoiGian& other) const { return !(*this < other); }
    bool operator==(const ThoiGian& other) const {
        return tongSoPhut() == other.tongSoPhut();
    }
};

ostream& operator<<(ostream& os, const ThoiGian& t) {
    os << setfill('0') << setw(2) << t.getNgay() << "/"
       << setw(2) << t.getThang() << "/" << t.getNam() << " "
       << setw(2) << t.getGio() << ":" << setw(2) << t.getPhut()
       << setfill(' ');
    return os;
}

// ======================================
// BANG GIA TAM THOI
// !!! Day chi la ban TAM de file nay chay doc lap.
// !!! Khi ghep code, XOA doan nay va dung BangGia that cua TV3.
// !!! Hai ben can thong nhat giao dien: tinh(soGio, soCho) tra ve tien (dong).
// ======================================

class BangGia {
public:
    virtual ~BangGia() {
    }
    virtual long tinh(int soGio, int soCho) const = 0;
    virtual string layTen() const = 0;
};

class GiaTheoGioTam : public BangGia {
public:
    long tinh(int soGio, int soCho) const override {
        return 3000L * soGio * soCho;
    }
    string layTen() const override {
        return "Theo gio (tam)";
    }
};

// ======================================
// LOP VE (TRUU TUONG)
// ======================================

class Ve {
protected:
    string maVe;
    string bienSo;
    string loaiXe;
    int soCho;
    ThoiGian gioVao;
    ThoiGian gioRa;
    bool daRa;
    long phiDaThu;

public:
    Ve(const string& maVe, const string& bienSo, const string& loaiXe,
       int soCho, const ThoiGian& gioVao)
        : maVe(maVe), bienSo(bienSo), loaiXe(loaiXe), soCho(soCho),
          gioVao(gioVao), gioRa(gioVao), daRa(false), phiDaThu(0) {
    }

    virtual ~Ve() {
    }

    string getMaVe() const { return maVe; }
    string getBienSo() const { return bienSo; }
    string getLoaiXe() const { return loaiXe; }
    int getSoCho() const { return soCho; }
    ThoiGian getGioVao() const { return gioVao; }
    ThoiGian getGioRa() const { return gioRa; }
    bool daRoi() const { return daRa; }
    long getPhiDaThu() const { return phiDaThu; }

    // Lam tron len theo gio, toi thieu 1 gio (61 phut -> 2 gio)
    int soGioGui(const ThoiGian& thoiDiemRa) const {
        long long phut = thoiDiemRa - gioVao;
        if (phut < 0) {
            throw LoiNghiepVu("Gio ra som hon gio vao");
        }
        int gio = (int)((phut + 59) / 60);
        return gio < 1 ? 1 : gio;
    }

    void danhDauRa(const ThoiGian& thoiDiemRa, long phi) {
        gioRa = thoiDiemRa;
        phiDaThu = phi;
        daRa = true;
    }

    virtual string layLoaiVe() const = 0;

    virtual long tinhPhi(const ThoiGian& thoiDiemRa,
                         const BangGia& bangGia) const = 0;

    virtual void hienThiThongTin() const {
        cout << "Ma ve   : " << maVe << " (" << layLoaiVe() << ")" << endl;
        cout << "Bien so : " << bienSo << " - " << loaiXe << endl;
        cout << "Gio vao : " << gioVao << endl;
        if (daRa) {
            cout << "Gio ra  : " << gioRa << endl;
            cout << "Phi     : " << phiDaThu << " dong" << endl;
        }
        else {
            cout << "Trang thai: dang gui" << endl;
        }
    }
};

// ======================================
// VE LUOT
// ======================================

class VeLuot : public Ve {
public:
    VeLuot(const string& maVe, const string& bienSo, const string& loaiXe,
           int soCho, const ThoiGian& gioVao)
        : Ve(maVe, bienSo, loaiXe, soCho, gioVao) {
    }

    string layLoaiVe() const override {
        return "Ve luot";
    }

    long tinhPhi(const ThoiGian& thoiDiemRa,
                 const BangGia& bangGia) const override {
        return bangGia.tinh(soGioGui(thoiDiemRa), soCho);
    }
};

// ======================================
// VE THANG
// ======================================

class VeThang : public VeLuot {
private:
    ThoiGian ngayHetHan;

public:
    VeThang(const string& maVe, const string& bienSo, const string& loaiXe,
            int soCho, const ThoiGian& gioVao, const ThoiGian& ngayHetHan)
        : VeLuot(maVe, bienSo, loaiXe, soCho, gioVao),
          ngayHetHan(ngayHetHan) {
    }

    ThoiGian getNgayHetHan() const { return ngayHetHan; }

    bool conHan(const ThoiGian& thoiDiem) const {
        return thoiDiem <= ngayHetHan;
    }

    string layLoaiVe() const override {
        return "Ve thang";
    }

    // Con han: mien phi. Het han trong luc gui: tinh nhu ve luot.
    long tinhPhi(const ThoiGian& thoiDiemRa,
                 const BangGia& bangGia) const override {
        if (conHan(thoiDiemRa)) {
            return 0;
        }
        return VeLuot::tinhPhi(thoiDiemRa, bangGia);
    }

    void hienThiThongTin() const override {
        Ve::hienThiThongTin();
        cout << "Het han : " << ngayHetHan << endl;
    }
};

// ======================================
// QUAN LY VE
// ======================================

class QuanLyVe {
private:
    vector<unique_ptr<Ve>> danhSachVe;
    map<string, ThoiGian> theThang;  // bien so -> thoi diem het han
    int soThuTu;

    static bool chuoiRong(const string& s) {
        for (char c : s) {
            if (c != ' ' && c != '\t') return false;
        }
        return true;
    }

    string sinhMaVe(char tienTo) {
        ostringstream os;
        os << tienTo << setfill('0') << setw(4) << ++soThuTu;
        return os.str();
    }

    Ve* timVeDangGuiTheoBienSo(const string& bienSo) const {
        for (const auto& v : danhSachVe) {
            if (!v->daRoi() && v->getBienSo() == bienSo) return v.get();
        }
        return nullptr;
    }

public:
    QuanLyVe() : soThuTu(0) {
    }

    // Dang ky ve thang: hieu luc 30 ngay. Tra ve thoi diem het han.
    ThoiGian dangKyVeThang(const string& bienSo, const ThoiGian& ngayDangKy) {
        if (chuoiRong(bienSo)) {
            throw LoiNghiepVu("Bien so khong duoc de trong");
        }
        auto it = theThang.find(bienSo);
        if (it != theThang.end() && ngayDangKy <= it->second) {
            ostringstream os;
            os << "Bien so " << bienSo << " da co ve thang con han den "
               << it->second;
            throw LoiNghiepVu(os.str());
        }
        ThoiGian hetHan = ngayDangKy.themNgay(30);
        theThang.insert_or_assign(bienSo, hetHan);
        return hetHan;
    }

    // Cap ve khi xe vao: co ve thang con han -> VeThang, nguoc lai -> VeLuot.
    // (BaiXe kiem tra con cho truoc, roi moi goi ham nay)
    const Ve& capVe(const string& bienSo, const string& loaiXe, int soCho,
                    const ThoiGian& gioVao) {
        if (chuoiRong(bienSo)) {
            throw LoiNghiepVu("Bien so khong duoc de trong");
        }
        if (soCho <= 0) {
            throw LoiNghiepVu("So cho chiem phai lon hon 0");
        }
        if (timVeDangGuiTheoBienSo(bienSo) != nullptr) {
            throw LoiNghiepVu("Xe co bien so " + bienSo + " dang gui trong bai");
        }

        auto it = theThang.find(bienSo);
        if (it != theThang.end() && gioVao <= it->second) {
            danhSachVe.push_back(make_unique<VeThang>(
                sinhMaVe('T'), bienSo, loaiXe, soCho, gioVao, it->second));
        }
        else {
            danhSachVe.push_back(make_unique<VeLuot>(
                sinhMaVe('L'), bienSo, loaiXe, soCho, gioVao));
        }
        return *danhSachVe.back();
    }

    // Doi chieu THEO MA VE (khong chi theo bien so)
    Ve& layVe(const string& maVe) const {
        for (const auto& v : danhSachVe) {
            if (v->getMaVe() == maVe) return *v;
        }
        throw LoiNghiepVu("Khong tim thay ve co ma " + maVe);
    }

    // Xe ra: tinh phi, danh dau da ra. Tra ve so tien.
    long traVe(const string& maVe, const ThoiGian& gioRa,
               const BangGia& bangGia) {
        Ve& v = layVe(maVe);
        if (v.daRoi()) {
            throw LoiNghiepVu("Ve " + maVe + " da duoc su dung, xe da ra");
        }
        long phi = v.tinhPhi(gioRa, bangGia);  // da hinh: moi loai ve tu tinh
        v.danhDauRa(gioRa, phi);
        return phi;
    }

    int soVeDangGui() const {
        int dem = 0;
        for (const auto& v : danhSachVe) {
            if (!v->daRoi()) dem++;
        }
        return dem;
    }

    // De TV3 (thong ke doanh thu) va TV4 (BaiXe) duyet ve
    const vector<unique_ptr<Ve>>& layDanhSachVe() const {
        return danhSachVe;
    }

    void hienThiDanhSach() const {
        if (danhSachVe.empty()) {
            cout << "Chua co ve nao." << endl;
            return;
        }
        for (const auto& v : danhSachVe) {
            v->hienThiThongTin();
            cout << "-----------------------" << endl;
        }
    }
};
