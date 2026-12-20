struct HetNhap {
};

const string DINH_DANG_GIO = "YYYY-MM-DD HH:MM";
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
string docDong(const string& loiNhac) {
    cout << loiNhac;

    string s;
    if (!getline(cin, s)) {
        throw HetNhap();
    }

    return catTrang(s);
}
int docSo(const string& loiNhac, int tu, int den) {
    while (true) {
        string s = docDong(loiNhac);

        if (s.empty()) {
            cout << "Khong duoc de trong. Nhap lai." << endl;
            continue;
        }

        int n = 0;
        size_t vt = 0;

        try {
            n = stoi(s, &vt);
        }
        catch (const invalid_argument&) {
            cout << "Vui long nhap so nguyen. Nhap lai." << endl;
            continue;
        }
        catch (const out_of_range&) {
            cout << "So qua lon. Nhap lai." << endl;
            continue;
        }

        if (vt != s.size()) {
            cout << "Co ky tu thua sau so. Nhap lai." << endl;
            continue;
        }

        if (n < tu || n > den) {
            cout << "Gia tri phai tu " << tu << " den " << den
                 << ". Nhap lai." << endl;
            continue;
        }

        return n;
    }
}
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
void menuVao(BaiXe& bai) {
    int loai = docSo("1. Ve luot   2. Ve thang da dang ky: ", 1, 2);

    if (loai == 1) {
        int loaiXe = docSo("1. Xe may   2. Xe dien   3. O to: ", 1, 3);
        string bien = docDong("Bien so (vi du XM01): ");
        ThoiGian t = docThoiGian("Gio vao ");

        string ma = bai.xeVao(loaiXe, bien, t);
        cout << "Xe vao thanh cong. Ma ve: " << ma << endl;
    }
    else {
        string ma = docDong("Ma ve thang: ");
        string bien = docDong("Bien so: ");
        ThoiGian t = docThoiGian("Gio vao ");

        bai.xeVaoThang(ma, bien, t);
        cout << "Xe vao thanh cong (ve thang)." << endl;
    }
}

void menuRa(BaiXe& bai) {
    string ma = docDong("Ma ve: ");
    string bien = docDong("Bien so: ");
    ThoiGian t = docThoiGian("Gio ra ");

    KetQuaRa kq = bai.xeRa(ma, bien, t);
    cout << "Da gui " << kq.soPhut << " phut. Phi: " << kq.phi << " dong." << endl;
}

void menuSoDo(BaiXe& bai) {
    bai.soDo();
}

void menuThang(BaiXe& bai) {
    int loaiXe = docSo("1. Xe may   2. Xe dien   3. O to: ", 1, 3);
    string bien = docDong("Bien so: ");
    ThoiGian t = docThoiGian("Ngay dang ky ");

    DangKy dk = bai.dangKyThang(loaiXe, bien, t);
    cout << "Ma ve thang: " << dk.ma << ". Da thu " << dk.phi
         << " dong. Han den " << dk.han.toString() << "." << endl;
}
void menuGia(BaiXe& bai) {
    cout << "Bang gia hien tai: " << bai.bangGia() << endl;
    cout << "1. Theo gio: 5000/gio" << endl;
    cout << "2. Theo luot: 10000/luot" << endl;
    cout << "3. Bac thang: gio dau 8000, sau do 3000/gio" << endl;

    int n = docSo("Chon bang gia: ", 1, 3);
    bai.doiBangGia(n);
    cout << "Da doi bang gia: " << bai.bangGia() << endl;
}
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
