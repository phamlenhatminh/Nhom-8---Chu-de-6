// Thoi gian luu bang so phut ke tu 00:00 ngay 1970-01-01.
// Tinh ngay thang theo lich that (co nam nhuan).
class ThoiGian {
private:
    long long phut;

    static bool namNhuan(int nam) {
        return (nam % 4 == 0 && nam % 100 != 0) || nam % 400 == 0;
    }

    static int soNgayThang(int nam, int thang) {
        static const int ngay[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        if (thang == 2 && namNhuan(nam)) {
            return 29;
        }
        return ngay[thang - 1];
    }

    // So ngay ke tu 1970-01-01 den ngay y-m-d
    static long long ngayTuLich(int y, int m, int d) {
        if (m <= 2) {
            y--;
        }
        long long era = (y >= 0 ? y : y - 399) / 400;
        long long yoe = y - era * 400;
        long long doy = (153 * (m > 2 ? m - 3 : m + 9) + 2) / 5 + d - 1;
        long long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
        return era * 146097 + doe - 719468;
    }

    // Ngan nguoc lai: tu so ngay ra y-m-d
    static void lichTuNgay(long long z, int& y, int& m, int& d) {
        z += 719468;
        long long era = (z >= 0 ? z : z - 146096) / 146097;
        long long doe = z - era * 146097;
        long long yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
        long long doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
        long long mp = (5 * doy + 2) / 153;
        d = (int)(doy - (153 * mp + 2) / 5 + 1);
        m = (int)(mp < 10 ? mp + 3 : mp - 9);
        y = (int)(yoe + era * 400);
        if (m <= 2) {
            y++;
        }
    }

    static string haiChuSo(int n) {
        return (n < 10 ? "0" : "") + soSangChuoi(n);
    }

public:
    ThoiGian() {
        phut = 0;
    }

    explicit ThoiGian(long long phut) {
        this->phut = phut;
    }

    // Doc "YYYY-MM-DD HH:MM"; sai dinh dang hoac gia tri thi nem invalid_argument
    static ThoiGian parse(const string& s) {
        if (s.size() != 16 || s[4] != '-' || s[7] != '-' || s[10] != ' ' || s[13] != ':') {
            throw invalid_argument("Sai dinh dang thoi gian");
        }
        for (int i = 0; i < 16; i++) {
            if (i == 4 || i == 7 || i == 10 || i == 13) {
                continue;
            }
            if (!isdigit((unsigned char)s[i])) {
                throw invalid_argument("Thoi gian chi gom chu so");
            }
        }

        int nam = chuoiSangSo(s.substr(0, 4));
        int th = chuoiSangSo(s.substr(5, 2));
        int ng = chuoiSangSo(s.substr(8, 2));
        int g = chuoiSangSo(s.substr(11, 2));
        int p = chuoiSangSo(s.substr(14, 2));

        if (nam < 2000 || nam > 2100 || th < 1 || th > 12) {
            throw invalid_argument("Nam hoac thang khong hop le");
        }
        if (ng < 1 || ng > soNgayThang(nam, th)) {
            throw invalid_argument("Ngay khong hop le");
        }
        if (g > 23 || p > 59) {
            throw invalid_argument("Gio hoac phut khong hop le");
        }

        return ThoiGian(ngayTuLich(nam, th, ng) * MOT_NGAY + g * 60 + p);
    }

    // So thu tu ngay (dung lam khoa de thong ke theo ngay)
    long long ngay() const {
        return phut / MOT_NGAY;
    }

    int gio() const {
        return (int)(phut % MOT_NGAY / 60);
    }

    ThoiGian congPhut(long long soPhut) const {
        return ThoiGian(phut + soPhut);
    }

    // Hieu hai thoi diem, tinh bang phut
    long long operator-(const ThoiGian& khac) const {
        return phut - khac.phut;
    }

    bool operator<(const ThoiGian& khac) const {
        return phut < khac.phut;
    }

    string toString() const {
        int y, m, d;
        lichTuNgay(ngay(), y, m, d);
        return soSangChuoi(y) + "-" + haiChuSo(m) + "-" + haiChuSo(d) + " "
             + haiChuSo(gio()) + ":" + haiChuSo((int)(phut % 60));
    }
};

// Lam tron gio len, toi thieu 1 gio: 0 phut -> 1, 60 phut -> 1, 61 phut -> 2
int gio(long long soPhut) {
    if (soPhut <= 0) {
        return 1;
    }
    return (int)((soPhut + 59) / 60);
}

// Bang gia (TV3) duoc Ve dung de tinh phi
class BangGia {
public:
    virtual ~BangGia() {
    }

    // Phi cho MOT o voi soGio gio da lam tron
    virtual long long tinhPhi(int soGio) const = 0;
    virtual string layTen() const = 0;
};

class Ve {
protected:
    string ma;
    unique_ptr<PhuongTien> xe;
    ThoiGian vao;
    bool dangTrongBai;

public:
    Ve(string ma, unique_ptr<PhuongTien> xe) {
        this->ma = ma;
        this->xe = move(xe);
        dangTrongBai = false;
    }

    virtual ~Ve() {
    }

    string getMa() const {
        return ma;
    }

    const PhuongTien& getXe() const {
        return *xe;
    }

    ThoiGian getVao() const {
        return vao;
    }

    bool trongBai() const {
        return dangTrongBai;
    }

    void vaoBai(const ThoiGian& t) {
        vao = t;
        dangTrongBai = true;
    }

    void raBai() {
        dangTrongBai = false;
    }

    virtual long long tinhPhi(const ThoiGian& ra, const BangGia& gia) const = 0;
    virtual bool laVeThang() const = 0;

    // Ve con hieu luc tai thoi diem t (de kiem tra trung bien so)
    virtual bool conHieuLuc(const ThoiGian& t) const = 0;
};

class VeLuot : public Ve {
public:
    VeLuot(string ma, unique_ptr<PhuongTien> xe) : Ve(ma, move(xe)) {
    }

    long long tinhPhi(const ThoiGian& ra, const BangGia& gia) const override {
        int soGio = gio(ra - vao);
        return gia.tinhPhi(soGio) * xe->kichThuocChiem();
    }

    bool laVeThang() const override {
        return false;
    }

    bool conHieuLuc(const ThoiGian&) const override {
        return false;
    }
};

class VeThang : public VeLuot {
private:
    ThoiGian han;

public:
    VeThang(string ma, unique_ptr<PhuongTien> xe, const ThoiGian& dangKy)
        : VeLuot(ma, move(xe)) {
        han = dangKy.congPhut(HAN_VE);
    }

    ThoiGian getHan() const {
        return han;
    }

    // Da tra tien luc dang ky, chi tinh them phan thoi gian qua han
    long long tinhPhi(const ThoiGian& ra, const BangGia& gia) const override {
        if (!(han < ra)) {
            return 0;
        }
        int gioQuaHan = gio(ra - han);
        return gia.tinhPhi(gioQuaHan) * xe->kichThuocChiem();
    }

    bool laVeThang() const override {
        return true;
    }

    bool conHieuLuc(const ThoiGian& t) const override {
        return t < han;
    }
};

// Ket qua cua mot lan dang ky ve thang
struct DangKy {
    string ma;
    long long phi;
    ThoiGian han;
};

// ham menu
// dang ky ve thang
void menuThang(BaiXe& bai) {
    int loaiXe = docSo("1. Xe may   2. Xe dien   3. O to: ", 1, 3);
    string bien = docDong("Bien so: ");
    ThoiGian t = docThoiGian("Ngay dang ky ");

    DangKy dk = bai.dangKyThang(loaiXe, bien, t);
    cout << "Ma ve thang: " << dk.ma << ". Da thu " << dk.phi
         << " dong. Han den " << dk.han.toString() << "." << endl;
}
