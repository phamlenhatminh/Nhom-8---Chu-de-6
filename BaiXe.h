
#ifndef BAIXE_H
#define BAIXE_H

#include <vector>
#include <memory>
#include <string>

#include "PhuongTien.h"
#include "ThoiGian.h"
#include "Ve.h"
#include "BangGia.h"

using namespace std;

// Ket qua cua mot lan xe ra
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
    ThoiGian moc;

    // Tim vi tri ve trong danh sach, -1 neu khong co
    int timVe(const string& ma) const;

    // Kiem tra trung bien so
    bool trungBien(const string& bien, const ThoiGian& t) const;

    // Tao ma ve duy nhat
    string taoMa();

    // Chiếm chỗ đỗ cho xe
    void chiemCho(Ve& ve, const ThoiGian& t);

    // Tinh so phut xe do trong mot khoang thoi gian
    static long long phutTrung(
        const ThoiGian& vao,
        const ThoiGian& ra,
        const ThoiGian& dau,
        const ThoiGian& cuoi
    );

public:
    BaiXe(int soO = SO_O);

    BaiXe(const BaiXe&) = delete;
    BaiXe& operator=(const BaiXe&) = delete;

    int sucChua() const;
    int soOTrong() const;

    string bangGia() const;

    void kiemTraMoc(const ThoiGian& t) const;
    void datMoc(const ThoiGian& t);
    ThoiGian getMoc() const;

    string xeVao(int loai, const string& bien, const ThoiGian& t);

    void xeVaoThang(
        const string& ma,
        const string& bien,
        const ThoiGian& t
    );

    KetQuaRa xeRa(
        const string& ma,
        const string& bien,
        const ThoiGian& t
    );

    DangKy dangKyThang(
        int loai,
        const string& bien,
        const ThoiGian& t
    );

    void soDo() const;

    void doiBangGia(int n);

    long long doanhThu(long long ngay) const;

    bool mucSuDung(
        long long ngay,
        int gio,
        double& tyLe
    ) const;
};

#endif
