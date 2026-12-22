#ifndef THOIGIAN_H
#define THOIGIAN_H

#include <string>
using namespace std;

// =====================================================
// TV2 - TRAN BAO CHI
// QUAN LY THOI GIAN
// =====================================================

const int MOT_NGAY = 24 * 60;
const int HAN_VE = 30 * MOT_NGAY;

class ThoiGian {
private:
    long long phut;

    static bool namNhuan(int nam);
    static int soNgayThang(int nam, int thang);

    static long long ngayTuLich(int y, int m, int d);

    static void lichTuNgay(
        long long z, int& y, int& m, int& d
    );

    static string haiChuSo(int n);

public:
    ThoiGian();
    explicit ThoiGian(long long phut);

    static ThoiGian parse(const string& s);

    long long ngay() const;
    int gio() const;

    ThoiGian congPhut(long long soPhut) const;

    long long operator-(const ThoiGian& khac) const;
    bool operator<(const ThoiGian& khac) const;

    string toString() const;
};

#endif
