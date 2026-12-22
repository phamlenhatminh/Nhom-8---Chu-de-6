#include "ThoiGian.h"

#include <stdexcept>
#include <cctype>
#include <string>

ThoiGian::ThoiGian() : phut(0) {
}

ThoiGian::ThoiGian(long long phut) : phut(phut) {
}

bool ThoiGian::namNhuan(int nam) {
    return (nam % 4 == 0 && nam % 100 != 0)
           || nam % 400 == 0;
}

int ThoiGian::soNgayThang(int nam, int thang) {
    static const int ngay[12] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (thang == 2 && namNhuan(nam)) {
        return 29;
    }

    return ngay[thang - 1];
}

long long ThoiGian::ngayTuLich(
    int y, int m, int d) {

    if (m <= 2) {
        y--;
    }

    long long era = (y >= 0 ? y : y - 399) / 400;
    long long yoe = y - era * 400;

    long long doy =
        (153 * (m > 2 ? m - 3 : m + 9) + 2) / 5
        + d - 1;

    long long doe =
        yoe * 365 + yoe / 4 - yoe / 100 + doy;

    return era * 146097 + doe - 719468;
}

void ThoiGian::lichTuNgay(
    long long z, int& y, int& m, int& d) {

    z += 719468;

    long long era =
        (z >= 0 ? z : z - 146096) / 146097;

    long long doe = z - era * 146097;

    long long yoe =
        (doe - doe / 1460 + doe / 36524
         - doe / 146096) / 365;

    long long doy =
        doe - (365 * yoe + yoe / 4 - yoe / 100);

    long long mp = (5 * doy + 2) / 153;

    d = (int)(doy - (153 * mp + 2) / 5 + 1);

    m = (int)(mp < 10 ? mp + 3 : mp - 9);

    y = (int)(yoe + era * 400);

    if (m <= 2) {
        y++;
    }
}

string ThoiGian::haiChuSo(int n) {
    return (n < 10 ? "0" : "") + to_string(n);
}

ThoiGian ThoiGian::parse(const string& s) {
    if (s.size() != 16 || s[4] != '-'
        || s[7] != '-' || s[10] != ' '
        || s[13] != ':') {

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

    return ThoiGian(
        ngayTuLich(nam, th, ng) * MOT_NGAY + g * 60 + p
    );
}

long long ThoiGian::ngay() const {
    return phut / MOT_NGAY;
}

int ThoiGian::gio() const {
    return (int)(phut % MOT_NGAY / 60);
}

ThoiGian ThoiGian::congPhut(long long soPhut) const {
    return ThoiGian(phut + soPhut);
}

long long ThoiGian::operator-(
    const ThoiGian& khac) const {

    return phut - khac.phut;
}

bool ThoiGian::operator<(
    const ThoiGian& khac) const {

    return phut < khac.phut;
}

string ThoiGian::toString() const {
    int y, m, d;

    lichTuNgay(ngay(), y, m, d);

    return to_string(y) + "-" + haiChuSo(m) + "-"
         + haiChuSo(d) + " " + haiChuSo(gio()) + ":"
         + haiChuSo((int)(phut % 60));
}
