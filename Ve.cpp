#include "Ve.h"
#include "BangGia.h"

#include <utility>

// =====================================================
// TV2 - TRAN BAO CHI
// CAI DAT VE LUOT VA VE THANG
// =====================================================

Ve::Ve(const string& ma, unique_ptr<PhuongTien> xe)
    : ma(ma), xe(move(xe)), dangTrongBai(false) {
}

Ve::~Ve() {
}

string Ve::getMa() const {
    return ma;
}

const PhuongTien& Ve::getXe() const {
    return *xe;
}

ThoiGian Ve::getVao() const {
    return vao;
}

bool Ve::trongBai() const {
    return dangTrongBai;
}

void Ve::vaoBai(const ThoiGian& t) {
    vao = t;
    dangTrongBai = true;
}

void Ve::raBai() {
    dangTrongBai = false;
}

// VE LUOT

VeLuot::VeLuot(
    const string& ma,
    unique_ptr<PhuongTien> xe
) : Ve(ma, move(xe)) {
}

long long VeLuot::tinhPhi(
    const ThoiGian& ra,
    const BangGia& gia
) const {

    int soGio = gio(ra - vao);

    return gia.tinhPhi(soGio) * xe->kichThuocChiem();
}

bool VeLuot::dungMotLan() const {
    return true;
}

bool VeLuot::conHieuLuc(const ThoiGian&) const {
    return false;
}

// VE THANG

VeThang::VeThang(
    const string& ma,
    unique_ptr<PhuongTien> xe,
    const ThoiGian& dangKy
) : VeLuot(ma, move(xe)),
    han(dangKy.congPhut(HAN_VE)) {
}

ThoiGian VeThang::getHan() const {
    return han;
}

long long VeThang::tinhPhi(
    const ThoiGian& ra,
    const BangGia& gia
) const {

    if (!(han < ra)) {
        return 0;
    }

    int gioQuaHan = gio(ra - han);

    return gia.tinhPhi(gioQuaHan) * xe->kichThuocChiem();
}

bool VeThang::dungMotLan() const {
    return false;
}

bool VeThang::conHieuLuc(const ThoiGian& t) const {
    return t < han;
}

// LAM TRON SO GIO

int gio(long long soPhut) {
    if (soPhut <= 0) {
        return 1;
    }

    return (int)((soPhut + 59) / 60);
}
