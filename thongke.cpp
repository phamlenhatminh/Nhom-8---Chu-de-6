
// TV3: thong ke doanh thu va muc su dung theo gio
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
