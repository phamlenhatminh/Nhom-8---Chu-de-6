// =====================================================
// THANH VIEN 1: QUAN LY PHUONG TIEN, FACTORY VA CHO DO
// =====================================================

// Lop cha truu tuong PhuongTien
class PhuongTien {
protected:
    string bienSo;

public:
    PhuongTien(string bienSo) {
        this->bienSo = bienSo;
    }

    virtual ~PhuongTien() {}

    string getBienSo() const {
        return bienSo;
    }

    // So o do ma phuong tien chiem
    virtual int kichThuocChiem() const = 0;

    // Ten loai phuong tien
    virtual string layTenLoai() const = 0;

    virtual void hienThiThongTin() const {
        cout << "Loai xe: " << layTenLoai() << endl;
        cout << "Bien so: " << bienSo << endl;
        cout << "So o chiem: " << kichThuocChiem() << endl;
    }
};


// Lop trung gian XeHaiBanh
class XeHaiBanh : public PhuongTien {
public:
    XeHaiBanh(string bienSo) : PhuongTien(bienSo) {}

    int kichThuocChiem() const override {
        return 1;
    }

    // Lop XeHaiBanh la lop truu tuong
    virtual string layTenLoai() const override = 0;
};


// Lop XeMay
class XeMay : public XeHaiBanh {
public:
    XeMay(string bienSo) : XeHaiBanh(bienSo) {}

    string layTenLoai() const override {
        return "Xe may";
    }
};


// Lop XeDien
class XeDien : public XeMay {
public:
    XeDien(string bienSo) : XeMay(bienSo) {}

    string layTenLoai() const override {
        return "Xe dien";
    }
};


// Lop XeOTo
class XeOTo : public PhuongTien {
public:
    XeOTo(string bienSo) : PhuongTien(bienSo) {}

    int kichThuocChiem() const override {
        return 4;
    }

    string layTenLoai() const override {
        return "O to";
    }
};


// Factory tao doi tuong phuong tien
class PhuongTienFactory {
public:
    // Chuan hoa bien so thanh chu in hoa
    static string chuanHoa(string bienSo) {
        for (int i = 0; i < (int)bienSo.length(); i++) {
            bienSo[i] = (char)toupper((unsigned char)bienSo[i]);
        }

        return bienSo;
    }

    // Kiem tra bien so hop le
    static bool bienSoHopLe(const string& bienSo) {
        if (bienSo.length() < 3 || bienSo.length() > 12) {
            return false;
        }

        for (int i = 0; i < (int)bienSo.length(); i++) {
            char c = bienSo[i];

            if (!isalnum((unsigned char)c) && c != '-') {
                return false;
            }
        }

        return true;
    }

    // Tao phuong tien theo ma loai
    // 1: Xe may
    // 2: Xe dien
    // 3: O to
    static unique_ptr<PhuongTien> tao(int loai, string bienSo) {
        bienSo = chuanHoa(bienSo);

        if (!bienSoHopLe(bienSo)) {
            throw invalid_argument("Bien so xe khong hop le!");
        }

        if (loai == 1) {
            return unique_ptr<PhuongTien>(new XeMay(bienSo));
        }
        else if (loai == 2) {
            return unique_ptr<PhuongTien>(new XeDien(bienSo));
        }
        else if (loai == 3) {
            return unique_ptr<PhuongTien>(new XeOTo(bienSo));
        }

        throw invalid_argument("Loai phuong tien khong hop le!");
    }
};


// Lop ChoDo quan ly tung o do trong bai xe
class ChoDo {
private:
    int maCho;
    string maVe;

public:
    ChoDo(int maCho) {
        this->maCho = maCho;
        this->maVe = "";
    }

    int getMaCho() const {
        return maCho;
    }

    string getMaVe() const {
        return maVe;
    }

    // Kiem tra cho do co trong hay khong
    bool conTrong() const {
        return maVe.empty();
    }

    // Gan ma ve cho cho do
    void datVe(const string& maVe) {
        this->maVe = maVe;
    }

    // Giai phong cho do
    void giaiPhong() {
        maVe = "";
    }
};
