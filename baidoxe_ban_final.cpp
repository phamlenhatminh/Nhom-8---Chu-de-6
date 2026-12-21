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
// TRAN BAO CHI: THOI GIAN, VE, DANG KY VE THANG
// =====================================================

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
        return (n < 10 ? "0" : "") + to_string(n);
    }

public:
    ThoiGian() : phut(0) {
    }

    explicit ThoiGian(long long phut) : phut(phut) {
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

        int nam = stoi(s.substr(0, 4));
        int th = stoi(s.substr(5, 2));
        int ng = stoi(s.substr(8, 2));
        int g = stoi(s.substr(11, 2));
        int p = stoi(s.substr(14, 2));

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
        return to_string(y) + "-" + haiChuSo(m) + "-" + haiChuSo(d) + " "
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
    Ve(const string& ma, unique_ptr<PhuongTien> xe)
        : ma(ma), xe(move(xe)), dangTrongBai(false) {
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
    // Ve luot dung mot lan roi bi xoa; ve thang duoc giu lai
    virtual bool dungMotLan() const = 0;

    // Ve con hieu luc tai thoi diem t (de kiem tra trung bien so)
    virtual bool conHieuLuc(const ThoiGian& t) const = 0;
};

class VeLuot : public Ve {
public:
    VeLuot(const string& ma, unique_ptr<PhuongTien> xe) : Ve(ma, move(xe)) {
    }

    long long tinhPhi(const ThoiGian& ra, const BangGia& gia) const override {
        int soGio = gio(ra - vao);
        return gia.tinhPhi(soGio) * xe->kichThuocChiem();
    }

    bool dungMotLan() const override {
        return true;
    }

    bool conHieuLuc(const ThoiGian&) const override {
        return false;
    }
};

class VeThang : public VeLuot {
private:
    ThoiGian han;

public:
    VeThang(const string& ma, unique_ptr<PhuongTien> xe, const ThoiGian& dangKy)
        : VeLuot(ma, move(xe)), han(dangKy.congPhut(HAN_VE)) {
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

    bool dungMotLan() const override {
        return false;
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

// =====================================================
// NGUYEN NGOC BAO TRANG: BANG GIA, GIAO DICH
// =====================================================

class TheoGio : public BangGia {
public:
    long long tinhPhi(int soGio) const override {
        return 5000LL * soGio;
    }

    string layTen() const override {
        return "Theo gio (5000/gio)";
    }
};

class TheoLuot : public BangGia {
public:
    long long tinhPhi(int) const override {
        return 10000;
    }

    string layTen() const override {
        return "Theo luot (10000/luot)";
    }
};

class BacThang : public BangGia {
public:
    // Gio dau 8000, moi gio tiep theo 3000
    long long tinhPhi(int soGio) const override {
        return 8000 + (soGio - 1) * 3000LL;
    }

    string layTen() const override {
        return "Bac thang (gio dau 8000, sau do 3000/gio)";
    }
};

struct GiaoDich {
    ThoiGian luc;
    long long tien;
};

// Moi lan xe do, giu lai de thong ke sau khi xe da ra
struct LuotDo {
    ThoiGian vao;
    ThoiGian ra;
    int soO;
};

// =====================================================
// DAM THI LAN ANH: BAI XE (XE VAO, XE RA)
// =====================================================

struct KetQuaRa {
    long long soPhut;
    long long phi;
};

class BaiXe {
private:
    vector<ChoDo> cho;
    vector<unique_ptr<Ve>> dsVe;
    vector<LuotDo> lichSu;
    vector<GiaoDich> giaoDich;
    unique_ptr<BangGia> gia;
    int maTiep;
    ThoiGian moc;   // thoi diem giao dich gan nhat

    // Vi tri ve trong danh sach, -1 neu khong co
    int timVe(const string& ma) const {
        string m = PhuongTienFactory::chuanHoa(ma);
        for (int i = 0; i < (int)dsVe.size(); i++) {
            if (dsVe[i]->getMa() == m) {
                return i;
            }
        }
        return -1;
    }

    // Trung neu xe dang trong bai hoac con ve thang hieu luc
    bool trungBien(const string& bien, const ThoiGian& t) const {
        for (int i = 0; i < (int)dsVe.size(); i++) {
            if (dsVe[i]->getXe().getBienSo() == bien
                && (dsVe[i]->trongBai() || dsVe[i]->conHieuLuc(t))) {
                return true;
            }
        }
        return false;
    }

    // Ma ve duy nhat: V00001, V00002, ...
    string taoMa() {
        string so = to_string(maTiep++);
        while (so.size() < 5) {
            so = "0" + so;
        }
        return "V" + so;
    }

    void chiemCho(Ve& ve, const ThoiGian& t) {
        int can = ve.getXe().kichThuocChiem();
        for (int i = 0; i < (int)cho.size() && can > 0; i++) {
            if (cho[i].conTrong()) {
                cho[i].datVe(ve.getMa());
                can--;
            }
        }
        ve.vaoBai(t);
        moc = t;
    }

    // So phut xe do trong khoang [dau, cuoi)
    static long long phutTrung(const ThoiGian& vao, const ThoiGian& ra,
                               const ThoiGian& dau, const ThoiGian& cuoi) {
        ThoiGian a = vao < dau ? dau : vao;
        ThoiGian b = cuoi < ra ? cuoi : ra;
        if (!(a < b)) {
            return 0;
        }
        return b - a;
    }

public:
    BaiXe(int soO = SO_O) : gia(new TheoGio()), maTiep(1) {
        for (int i = 1; i <= soO; i++) {
            cho.push_back(ChoDo(i));
        }
    }

    BaiXe(const BaiXe&) = delete;
    BaiXe& operator=(const BaiXe&) = delete;

    int sucChua() const {
        return (int)cho.size();
    }

    int soOTrong() const {
        int dem = 0;
        for (int i = 0; i < (int)cho.size(); i++) {
            if (cho[i].conTrong()) {
                dem++;
            }
        }
        return dem;
    }

    string bangGia() const {
        return gia->layTen();
    }

    // Giao dich phai theo thu tu thoi gian
    void kiemTraMoc(const ThoiGian& t) const {
        if (t < moc) {
            throw invalid_argument("Thoi diem phai tu " + moc.toString() + " tro di");
        }
    }

    void datMoc(const ThoiGian& t) {
        kiemTraMoc(t);
        moc = t;
    }

    ThoiGian getMoc() const {
        return moc;
    }

    // Xe vao bang ve luot, tra ve ma ve
    string xeVao(int loai, const string& bien, const ThoiGian& t) {
        unique_ptr<PhuongTien> xe = PhuongTienFactory::tao(loai, bien);
        kiemTraMoc(t);

        if (trungBien(xe->getBienSo(), t)) {
            throw invalid_argument("Xe dang trong bai hoac da co ve thang con han");
        }
        if (soOTrong() < xe->kichThuocChiem()) {
            throw invalid_argument("Khong du cho do");
        }

        // Chi cap ma moi khi moi dieu kien deu hop le
        dsVe.push_back(unique_ptr<Ve>(new VeLuot(taoMa(), move(xe))));
        Ve& ve = *dsVe.back();
        chiemCho(ve, t);
        return ve.getMa();
    }

    // Xe co ve thang vao bai
    void xeVaoThang(const string& ma, const string& bien, const ThoiGian& t) {
        int i = timVe(ma);
        if (i == -1 || dsVe[i]->dungMotLan()) {
            throw invalid_argument("Khong tim thay ve thang");
        }
        Ve& ve = *dsVe[i];
        if (ve.getXe().getBienSo() != PhuongTienFactory::chuanHoa(bien)) {
            throw invalid_argument("Bien so khong khop voi ve");
        }
        if (ve.trongBai()) {
            throw invalid_argument("Xe da o trong bai");
        }
        kiemTraMoc(t);

        if (!ve.conHieuLuc(t)) {
            throw invalid_argument("Ve thang da het han");
        }
        if (soOTrong() < ve.getXe().kichThuocChiem()) {
            throw invalid_argument("Khong du cho do");
        }

        chiemCho(ve, t);
    }

    // Xe ra: tra ma ve truoc, sau do moi doi chieu bien so
    KetQuaRa xeRa(const string& ma, const string& bien, const ThoiGian& t) {
        int i = timVe(ma);
        if (i == -1 || !dsVe[i]->trongBai()) {
            throw invalid_argument("Khong co xe trong bai ung voi ma ve nay");
        }
        Ve& ve = *dsVe[i];
        if (ve.getXe().getBienSo() != PhuongTienFactory::chuanHoa(bien)) {
            throw invalid_argument("Sai bien so. Xe chua duoc ra");
        }
        kiemTraMoc(t);

        // Tinh phi bang bang gia hien tai luc xe ra
        KetQuaRa kq;
        kq.soPhut = t - ve.getVao();
        kq.phi = ve.tinhPhi(t, *gia);

        giaoDich.push_back({t, kq.phi});
        lichSu.push_back({ve.getVao(), t, ve.getXe().kichThuocChiem()});

        for (int j = 0; j < (int)cho.size(); j++) {
            if (cho[j].getMaVe() == ve.getMa()) {
                cho[j].giaiPhong();
            }
        }
        ve.raBai();
        moc = t;

        // Ve luot dung mot lan; ve thang giu lai de dung tiep
        if (ve.dungMotLan()) {
            dsVe.erase(dsVe.begin() + i);
        }
        return kq;
    }

    // Dang ky ve thang: thu tien va cap ma, chua chiem o
    DangKy dangKyThang(int loai, const string& bien, const ThoiGian& t) {
        unique_ptr<PhuongTien> xe = PhuongTienFactory::tao(loai, bien);
        kiemTraMoc(t);

        if (trungBien(xe->getBienSo(), t)) {
            throw invalid_argument("Xe dang trong bai hoac da co ve thang con han");
        }

        DangKy dk;
        dk.phi = GIA_THANG * xe->kichThuocChiem();
        dk.ma = taoMa();
        dsVe.push_back(unique_ptr<Ve>(new VeThang(dk.ma, move(xe), t)));
        dk.han = t.congPhut(HAN_VE);

        giaoDich.push_back({t, dk.phi});
        moc = t;
        return dk;
    }

    void soDo() const {
        for (int i = 0; i < (int)cho.size(); i++) {
            cout << "O " << cho[i].getMaCho() << ": ";
            if (cho[i].conTrong()) {
                cout << "Trong";
            }
            else {
                cout << "Ve " << cho[i].getMaVe();
            }
            cout << endl;
        }
        cout << "Con trong " << soOTrong() << "/" << sucChua() << " o." << endl;
    }

    // Doi bang gia, cac giao dich da ghi khong bi tinh lai
    void doiBangGia(int n) {
        if (n == 1) {
            gia.reset(new TheoGio());
        }
        else if (n == 2) {
            gia.reset(new TheoLuot());
        }
        else if (n == 3) {
            gia.reset(new BacThang());
        }
        else {
            throw invalid_argument("Bang gia khong hop le");
        }
    }

    long long doanhThu(long long ngay) const {
        long long tong = 0;
        for (int i = 0; i < (int)giaoDich.size(); i++) {
            if (giaoDich[i].luc.ngay() == ngay) {
                tong += giaoDich[i].tien;
            }
        }
        return tong;
    }

    // Muc su dung (%) cua gio `gio` trong ngay `ngay`, chi tinh den thoi diem hien tai.
    // Tra ve false neu gio do chua toi.
    bool mucSuDung(long long ngay, int gio, double& tyLe) const {
        ThoiGian dau(ngay * MOT_NGAY + gio * 60);
        ThoiGian cuoi = dau.congPhut(60);
        if (moc < cuoi) {
            cuoi = moc;
        }
        if (!(dau < cuoi)) {
            return false;
        }

        // O-phut da dung = so phut do * so o xe chiem
        long long tong = 0;
        for (int i = 0; i < (int)lichSu.size(); i++) {
            tong += phutTrung(lichSu[i].vao, lichSu[i].ra, dau, cuoi) * lichSu[i].soO;
        }
        for (int i = 0; i < (int)dsVe.size(); i++) {
            if (dsVe[i]->trongBai()) {
                tong += phutTrung(dsVe[i]->getVao(), moc, dau, cuoi)
                        * dsVe[i]->getXe().kichThuocChiem();
            }
        }

        tyLe = 100.0 * tong / ((double)sucChua() * (cuoi - dau));
        return true;
    }
};

// =====================================================
// NGUYEN DAM HUONG GIANG: NHAP LIEU AN TOAN
// =====================================================

// Nem ra khi het dau vao (Ctrl+D / het file khi chay tu file input)
struct HetNhap {
};

const string DINH_DANG_GIO = "YYYY-MM-DD HH:MM";

// Cat khoang trang dau/cuoi (ke ca '\r' khi file input kieu Windows)
string catTrang(const string& s) {
    size_t dau = 0;
    size_t cuoi = s.size();

    while (dau < cuoi && isspace((unsigned char)s[dau])) {
        dau++;
    }
    while (cuoi > dau && isspace((unsigned char)s[cuoi - 1])) {
        cuoi--;
    }

    return s.substr(dau, cuoi - dau);
}

// Doc mot dong; het dau vao thi nem HetNhap
string docDong(const string& loiNhac) {
    cout << loiNhac;

    string s;
    if (!getline(cin, s)) {
        throw HetNhap();
    }

    return catTrang(s);
}

// Doc so nguyen trong [tu, den]; sai thi bao loi va hoi lai
int docSo(const string& loiNhac, int tu, int den) {
    while (true) {
        string s = docDong(loiNhac);

        if (s.empty()) {
            cout << "Khong duoc de trong. Nhap lai." << endl;
            continue;
        }

        char* cuoi = NULL;
        errno = 0;
        long v = strtol(s.c_str(), &cuoi, 10);

        if (cuoi == s.c_str()) {
            cout << "Vui long nhap so nguyen. Nhap lai." << endl;
            continue;
        }
        if (errno == ERANGE || v > 2000000000L || v < -2000000000L) {
            cout << "So qua lon. Nhap lai." << endl;
            continue;
        }
        if (*cuoi != '\0') {
            cout << "Co ky tu thua sau so. Nhap lai." << endl;
            continue;
        }

        int n = (int)v;

        if (n < tu || n > den) {
            cout << "Gia tri phai tu " << tu << " den " << den
                 << ". Nhap lai." << endl;
            continue;
        }

        return n;
    }
}

// Doc ngay gio; sai dinh dang/gia tri thi hoi lai
ThoiGian docThoiGian(const string& loiNhac) {
    while (true) {
        string s = docDong(loiNhac + "(" + DINH_DANG_GIO + "): ");

        try {
            return ThoiGian::parse(s);
        }
        catch (const exception&) {
            cout << "Gio khong hop le (dinh dang " << DINH_DANG_GIO
                 << "). Nhap lai." << endl;
        }
    }
}

// =====================================================
// CAC HAM MENU (moi thanh vien mot phan)
// =====================================================

// TV4: xe vao
void menuVao(BaiXe& bai) {
    int loai = docSo("1. Ve luot   2. Ve thang da dang ky: ", 1, 2);

    if (loai == 1) {
        int loaiXe = docSo("1. Xe may   2. Xe dien   3. O to: ", 1, 3);
        string bien = docDong("Bien so (vi du XM01): ");
        ThoiGian t = docThoiGian("Gio vao ");

        string ma = bai.xeVao(loaiXe, bien, t);
        cout << "Xe vao thanh cong. Ma ve: " << ma << endl;
    }-
    else {
        string ma = docDong("Ma ve thang: ");
        string bien = docDong("Bien so: ");
        ThoiGian t = docThoiGian("Gio vao ");

        bai.xeVaoThang(ma, bien, t);
        cout << "Xe vao thanh cong (ve thang)." << endl;
    }
}

// TV4: xe ra
void menuRa(BaiXe& bai) {
    string ma = docDong("Ma ve: ");
    string bien = docDong("Bien so: ");
    ThoiGian t = docThoiGian("Gio ra ");

    KetQuaRa kq = bai.xeRa(ma, bien, t);
    cout << "Da gui " << kq.soPhut << " phut. Phi: " << kq.phi << " dong." << endl;
}

// TV1: so do o do
void menuSoDo(BaiXe& bai) {
    bai.soDo();
}

// TV2: dang ky ve thang
void menuThang(BaiXe& bai) {
    int loaiXe = docSo("1. Xe may   2. Xe dien   3. O to: ", 1, 3);
    string bien = docDong("Bien so: ");
    ThoiGian t = docThoiGian("Ngay dang ky ");

    DangKy dk = bai.dangKyThang(loaiXe, bien, t);
    cout << "Ma ve thang: " << dk.ma << ". Da thu " << dk.phi
         << " dong. Han den " << dk.han.toString() << "." << endl;
}

// TV3: doi bang gia
void menuGia(BaiXe& bai) {
    cout << "Bang gia hien tai: " << bai.bangGia() << endl;
    cout << "1. Theo gio: 5000/gio" << endl;
    cout << "2. Theo luot: 10000/luot" << endl;
    cout << "3. Bac thang: gio dau 8000, sau do 3000/gio" << endl;

    int n = docSo("Chon bang gia: ", 1, 3);
    bai.doiBangGia(n);
    cout << "Da doi bang gia: " << bai.bangGia() << endl;
}

// TV3: thong ke doanh thu va muc su dung theo gio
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
// PHAM LE NHAT MINH :MENU CHINH VA MAIN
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
