
#include "BaiXe.h"

#include <iostream>
#include <stdexcept>
#include <utility>

using namespace std;

// Tim vi tri ve trong danh sach, -1 neu khong co
int BaiXe::timVe(const string& ma) const {
    string m = PhuongTienFactory::chuanHoa(ma);

    for (int i = 0; i < (int)dsVe.size(); i++) {
        if (dsVe[i]->getMa() == m) {
            return i;
        }
    }

    return -1;
}

// Trung neu xe dang trong bai hoac con ve thang hieu luc
bool BaiXe::trungBien(const string& bien, const ThoiGian& t) const {
    for (int i = 0; i < (int)dsVe.size(); i++) {
        if (dsVe[i]->getXe().getBienSo() == bien
            && (dsVe[i]->trongBai() || dsVe[i]->conHieuLuc(t))) {
            return true;
        }
    }

    return false;
}

// Tao ma ve duy nhat: V00001, V00002, ...
string BaiXe::taoMa() {
    string so = to_string(maTiep++);

    while (so.size() < 5) {
        so = "0" + so;
    }

    return "V" + so;
}

// Chiếm chỗ đỗ cho xe
void BaiXe::chiemCho(Ve& ve, const ThoiGian& t) {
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
long long BaiXe::phutTrung(
    const ThoiGian& vao,
    const ThoiGian& ra,
    const ThoiGian& dau,
    const ThoiGian& cuoi
) {
    ThoiGian a = vao < dau ? dau : vao;
    ThoiGian b = cuoi < ra ? cuoi : ra;

    if (!(a < b)) {
        return 0;
    }

    return b - a;
}

// Khoi tao bai xe
BaiXe::BaiXe(int soO) : gia(new TheoGio()), maTiep(1) {
    for (int i = 1; i <= soO; i++) {
        cho.push_back(ChoDo(i));
    }
}

// Suc chua cua bai xe
int BaiXe::sucChua() const {
    return (int)cho.size();
}

// Dem so o dang trong
int BaiXe::soOTrong() const {
    int dem = 0;

    for (int i = 0; i < (int)cho.size(); i++) {
        if (cho[i].conTrong()) {
            dem++;
        }
    }

    return dem;
}

// Lay ten bang gia hien tai
string BaiXe::bangGia() const {
    return gia->layTen();
}

// Kiem tra thu tu thoi gian giao dich
void BaiXe::kiemTraMoc(const ThoiGian& t) const {
    if (t < moc) {
        throw invalid_argument(
            "Thoi diem phai tu " + moc.toString() + " tro di"
        );
    }
}

// Cap nhat moc thoi gian
void BaiXe::datMoc(const ThoiGian& t) {
    kiemTraMoc(t);
    moc = t;
}

ThoiGian BaiXe::getMoc() const {
    return moc;
}

// Xe vao bang ve luot
string BaiXe::xeVao(int loai, const string& bien, const ThoiGian& t) {
    unique_ptr<PhuongTien> xe = PhuongTienFactory::tao(loai, bien);

    kiemTraMoc(t);

    if (trungBien(xe->getBienSo(), t)) {
        throw invalid_argument(
            "Xe dang trong bai hoac da co ve thang con han"
        );
    }

    if (soOTrong() < xe->kichThuocChiem()) {
        throw invalid_argument("Khong du cho do");
    }

    // Chi cap ma moi khi moi dieu kien deu hop le
    dsVe.push_back(
        unique_ptr<Ve>(new VeLuot(taoMa(), move(xe)))
    );

    Ve& ve = *dsVe.back();

    chiemCho(ve, t);

    return ve.getMa();
}

// Xe co ve thang vao bai
void BaiXe::xeVaoThang(
    const string& ma,
    const string& bien,
    const ThoiGian& t
) {
    int i = timVe(ma);

    if (i == -1 || dsVe[i]->dungMotLan()) {
        throw invalid_argument("Khong tim thay ve thang");
    }

    Ve& ve = *dsVe[i];

    if (ve.getXe().getBienSo()
        != PhuongTienFactory::chuanHoa(bien)) {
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

// Xe ra
KetQuaRa BaiXe::xeRa(
    const string& ma,
    const string& bien,
    const ThoiGian& t
) {
    int i = timVe(ma);

    if (i == -1 || !dsVe[i]->trongBai()) {
        throw invalid_argument(
            "Khong co xe trong bai ung voi ma ve nay"
        );
    }

    Ve& ve = *dsVe[i];

    if (ve.getXe().getBienSo()
        != PhuongTienFactory::chuanHoa(bien)) {
        throw invalid_argument("Sai bien so. Xe chua duoc ra");
    }

    kiemTraMoc(t);

    // Tinh phi theo bang gia hien tai luc xe ra
    KetQuaRa kq;
    kq.soPhut = t - ve.getVao();
    kq.phi = ve.tinhPhi(t, *gia);

    giaoDich.push_back({t, kq.phi});

    lichSu.push_back({
        ve.getVao(),
        t,
        ve.getXe().kichThuocChiem()
    });

    // Giai phong cac o do cua ve
    for (int j = 0; j < (int)cho.size(); j++) {
        if (cho[j].getMaVe() == ve.getMa()) {
            cho[j].giaiPhong();
        }
    }

    ve.raBai();
    moc = t;

    // Ve luot dung mot lan; ve thang giu lai
    if (ve.dungMotLan()) {
        dsVe.erase(dsVe.begin() + i);
    }

    return kq;
}

// Dang ky ve thang: thu tien va cap ma, chua chiem o
DangKy BaiXe::dangKyThang(
    int loai,
    const string& bien,
    const ThoiGian& t
) {
    unique_ptr<PhuongTien> xe =
        PhuongTienFactory::tao(loai, bien);

    kiemTraMoc(t);

    if (trungBien(xe->getBienSo(), t)) {
        throw invalid_argument(
            "Xe dang trong bai hoac da co ve thang con han"
        );
    }

    DangKy dk;

    dk.phi = GIA_THANG * xe->kichThuocChiem();
    dk.ma = taoMa();

    dsVe.push_back(
        unique_ptr<Ve>(new VeThang(dk.ma, move(xe), t))
    );

    dk.han = t.congPhut(HAN_VE);

    giaoDich.push_back({t, dk.phi});

    moc = t;

    return dk;
}

// Hien thi so do bai xe
void BaiXe::soDo() const {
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

    cout << "Con trong " << soOTrong()
         << "/" << sucChua() << " o." << endl;
}

// Doi bang gia
void BaiXe::doiBangGia(int n) {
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

// Tinh doanh thu trong mot ngay
long long BaiXe::doanhThu(long long ngay) const {
    long long tong = 0;

    for (int i = 0; i < (int)giaoDich.size(); i++) {
        if (giaoDich[i].luc.ngay() == ngay) {
            tong += giaoDich[i].tien;
        }
    }

    return tong;
}

// Tinh muc su dung bai xe theo tung gio
bool BaiXe::mucSuDung(
    long long ngay,
    int gio,
    double& tyLe
) const {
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
        tong += phutTrung(
            lichSu[i].vao,
            lichSu[i].ra,
            dau,
            cuoi
        ) * lichSu[i].soO;
    }

    for (int i = 0; i < (int)dsVe.size(); i++) {
        if (dsVe[i]->trongBai()) {
            tong += phutTrung(
                dsVe[i]->getVao(),
                moc,
                dau,
                cuoi
            ) * dsVe[i]->getXe().kichThuocChiem();
        }
    }

    tyLe = 100.0 * tong /
           ((double)sucChua() * (cuoi - dau));

    return true;
}
