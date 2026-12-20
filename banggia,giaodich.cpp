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
