
// TV3: doi bang gia
void menuGia(BaiXe& bai) {
    cout << "Bang gia hien tai: " << bai.bangGia() << endl;
    cout << "1. Theo gio: 5000/gio" << endl;
    cout << "2. Theo luot: 10000/luot" << endl;
    cout << "3. Bac thang: gio dau 8000, sau do 3000/gio" << endl;

    int n = docSo("Chon bang gia: ", 1, 3);
    bai.doiBangGia(n);
    cout << "Da doi bang gia: " << bai.bangGia() << endl;
}
