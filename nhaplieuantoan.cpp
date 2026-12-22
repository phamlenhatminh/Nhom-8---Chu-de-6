
#include "NhapLieu.h"

#include <iostream>
#include <cctype>
#include <cstdlib>
#include <cerrno>

using namespace std;

// Dinh dang ngay gio
const string DINH_DANG_GIO = "YYYY-MM-DD HH:MM";

// Cat khoang trang dau/cuoi
// Ke ca ky tu '\r' khi doc file input kieu Windows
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

// Doc so nguyen trong khoang [tu, den]
// Nhap sai thi thong bao va yeu cau nhap lai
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

        if (errno == ERANGE
            || v > 2000000000L
            || v < -2000000000L) {
            cout << "So qua lon. Nhap lai." << endl;
            continue;
        }

        if (*cuoi != '\0') {
            cout << "Co ky tu thua sau so. Nhap lai." << endl;
            continue;
        }

        int n = (int)v;

        if (n < tu || n > den) {
            cout << "Gia tri phai tu " << tu
                 << " den " << den
                 << ". Nhap lai." << endl;
            continue;
        }

        return n;
    }
}

// Doc ngay gio; sai dinh dang/gia tri thi yeu cau nhap lai
ThoiGian docThoiGian(const string& loiNhac) {
    while (true) {
        string s = docDong(
            loiNhac + "(" + DINH_DANG_GIO + "): "
        );

        try {
            return ThoiGian::parse(s);
        }
        catch (const exception&) {
            cout << "Gio khong hop le (dinh dang "
                 << DINH_DANG_GIO
                 << "). Nhap lai." << endl;
        }
    }
}

///ahihi
///hjhjh
///jdhdhd
