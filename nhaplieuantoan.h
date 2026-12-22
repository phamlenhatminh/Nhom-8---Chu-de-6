
#ifndef NHAPLIEU_H
#define NHAPLIEU_H

#include <string>
#include "ThoiGian.h"

using namespace std;

// Nem ra khi het dau vao
struct HetNhap {
};

// Dinh dang ngay gio
extern const string DINH_DANG_GIO;

// Cat khoang trang dau va cuoi chuoi
string catTrang(const string& s);

// Doc mot dong tu ban phim
string docDong(const string& loiNhac);

// Doc so nguyen trong khoang [tu, den]
int docSo(const string& loiNhac, int tu, int den);

// Doc ngay gio theo dinh dang quy dinh
ThoiGian docThoiGian(const string& loiNhac);

#endif
