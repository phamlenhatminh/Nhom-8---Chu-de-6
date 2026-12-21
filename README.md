# QUẢN LÝ BÃI ĐỖ XE

**Bài tập lớn học phần Lập trình hướng đối tượng (INF211)**  
**Chủ đề 6: Quản lý bãi đỗ xe**

## 1. Giới thiệu dự án

Dự án xây dựng chương trình quản lý bãi đỗ xe bằng ngôn ngữ C++17, mô phỏng các nghiệp vụ cơ bản của một bãi đỗ xe trong tòa nhà.

Chương trình quản lý ba loại phương tiện gồm xe máy, xe điện và ô tô; hỗ trợ tiếp nhận xe vào, xử lý xe ra, quản lý vé gửi xe, tính phí và thống kê hoạt động của bãi.

- **Đơn vị:** Viện Công nghệ thông tin – Trường Đại học Sư phạm Hà Nội 2.
- **Học phần:** Lập trình hướng đối tượng (INF211).
- **Lớp:** K51B-SPTin.
- **Nhóm thực hiện:** Nhóm 8.
- **Giảng viên hướng dẫn:** Trần Tuấn Vinh.
- **Kho mã nguồn:** https://github.com/phamlenhatminh/Nhom-8---Chu-de-6

## 2. Chức năng chính

Chương trình triển khai 6 nhóm chức năng:

1. **Quản lý xe vào:** Tiếp nhận xe theo hình thức vé lượt hoặc vé tháng, kiểm tra biển số, kiểm tra sức chứa và cấp mã vé.
2. **Quản lý xe ra:** Tra cứu mã vé, đối chiếu biển số, tính phí và giải phóng các ô đỗ.
3. **Quản lý vé tháng:** Đăng ký vé tháng có thời hạn 30 ngày, kiểm tra hiệu lực và xử lý phí quá hạn.
4. **Quản lý sơ đồ chỗ đỗ:** Theo dõi trạng thái các ô đỗ và mức độ sử dụng của bãi.
5. **Quản lý bảng giá:** Hỗ trợ thay đổi giữa ba chiến lược tính phí.
6. **Thống kê:** Tính doanh thu theo ngày và tỷ lệ sử dụng bãi xe theo từng giờ.

## 3. Phạm vi và quy tắc nghiệp vụ

- Sức chứa mặc định: **20 ô đỗ quy ước**.
- Xe máy: chiếm 1 ô.
- Xe điện: chiếm 1 ô.
- Ô tô: chiếm 4 ô.
- Thời gian nhập theo định dạng `YYYY-MM-DD HH:MM`.
- Biển số được chuẩn hóa thành chữ in hoa và kiểm tra tính hợp lệ trước khi tiếp nhận.
- Các giao dịch hợp lệ phải diễn ra theo thứ tự thời gian không giảm.

### Các chiến lược tính phí

| Chiến lược | Mức phí |
|---|---|
| Theo giờ | 5.000 đồng/giờ/ô |
| Theo lượt | 10.000 đồng/lượt/ô |
| Bậc thang | 8.000 đồng giờ đầu, 3.000 đồng mỗi giờ tiếp theo/ô |

Số giờ tính phí được làm tròn lên và tối thiểu là 1 giờ.

### Vé tháng

- Thời hạn sử dụng: 30 ngày kể từ thời điểm đăng ký.
- Phí đăng ký: 150.000 đồng/ô/30 ngày.
- Xe ra trong thời hạn vé: miễn phí.
- Xe ra sau khi hết hạn: tính phí phần thời gian quá hạn theo bảng giá hiện hành.

Bảng giá được áp dụng tại thời điểm xe ra khỏi bãi.

## 4. Kiến thức lập trình hướng đối tượng áp dụng

Dự án vận dụng các kiến thức và kỹ thuật sau:

- **Đóng gói (Encapsulation):** Bảo vệ dữ liệu bên trong lớp thông qua các phạm vi truy cập và phương thức phù hợp.
- **Trừu tượng hóa (Abstraction):** Xây dựng các lớp cơ sở trừu tượng như `PhuongTien`, `Ve` và `BangGia`.
- **Kế thừa (Inheritance):** Tổ chức các lớp phương tiện, vé và bảng giá theo quan hệ kế thừa.
- **Đa hình (Polymorphism):** Sử dụng phương thức ảo để thực hiện hành vi tương ứng với kiểu đối tượng thực tế.
- **Factory Pattern:** Sử dụng `PhuongTienFactory` để khởi tạo đối tượng phương tiện phù hợp.
- **Strategy Pattern:** Tách biệt các thuật toán tính phí thông qua các lớp kế thừa `BangGia`.
- **RAII và Smart Pointer:** Sử dụng `unique_ptr` để quản lý vòng đời đối tượng và hạn chế rò rỉ bộ nhớ.

## 5. Công nghệ và môi trường

- Ngôn ngữ lập trình: C++.
- Chuẩn ngôn ngữ: C++17.
- Trình biên dịch: GCC hỗ trợ C++17.
- Môi trường phát triển: Visual Studio Code.
- Quản lý phiên bản: Git và GitHub.
- Giao diện: Console.
- Dữ liệu: Lưu trữ trong bộ nhớ RAM trong quá trình chạy chương trình.

Chương trình không sử dụng thư viện bên ngoài.

## 6. Tổ chức mã nguồn

Hiện tại, toàn bộ chương trình được tổ chức trong một tệp mã nguồn chính `baidoxebt.cpp`. Các phần được phân chia theo chức năng và đánh dấu bằng chú thích tương ứng với nhiệm vụ của từng thành viên.

| Thành viên | Phần mã nguồn phụ trách |
|---|---|
| TV1 – Phạm Lê Nhật Minh | Cây lớp phương tiện, `PhuongTienFactory`, `ChoDo`, sơ đồ chỗ đỗ |
| TV2 – Trần Bảo Chi | `ThoiGian`, `Ve`, `VeLuot`, `VeThang`, `DangKy`, đăng ký vé tháng |
| TV3 – Nguyễn Ngọc Bảo Trang | `BangGia`, `TheoGio`, `TheoLuot`, `BacThang`, `GiaoDich`, `LuotDo`, doanh thu và thống kê |
| TV4 – Đàm Thị Lan Anh | Lõi lớp `BaiXe`, xử lý xe vào, xe ra, cấp và giải phóng chỗ |
| TV5 – Nguyễn Đàm Hương Giang | Nhập liệu an toàn, menu chính và hàm `main()` |

Các thành viên phối hợp tích hợp, rà soát và kiểm thử mã nguồn để tạo thành chương trình hoàn chỉnh.

## 7. Biên dịch và chạy chương trình

Yêu cầu trình biên dịch hỗ trợ chuẩn C++17.

**Trên Linux, macOS hoặc MSYS2 UCRT64:**

```bash
g++ -std=c++17 -Wall -Wextra -o parking baidoxebt.cpp
./parking
```

**Trên Windows (PowerShell):**

```powershell
g++ -std=c++17 -Wall -Wextra -o parking.exe baidoxebt.cpp
.\parking.exe
```

**Trên Windows (Command Prompt):**

```cmd
g++ -std=c++17 -Wall -Wextra -o parking.exe baidoxebt.cpp
parking.exe
```

Trong Visual Studio Code, có thể sử dụng tác vụ build đã cấu hình bằng tổ hợp phím `Ctrl + Shift + B` nếu môi trường MSYS2 và đường dẫn trình biên dịch đã được thiết lập phù hợp.

## 8. Kiểm thử

Nhóm xây dựng và thực hiện **37 ca kiểm thử (KT01–KT37)**, bao gồm:

- Kiểm thử xe vào, xe ra và kiểm tra sức chứa.
- Kiểm thử mã vé, biển số và các trường hợp dữ liệu không hợp lệ.
- Kiểm thử ba chiến lược tính phí.
- Kiểm thử đăng ký, sử dụng và hết hạn vé tháng.
- Kiểm thử thống kê doanh thu và mức sử dụng bãi.
- Kiểm thử nhập liệu, menu và xử lý EOF.

Kết quả kiểm thử được tổng hợp trong báo cáo bài tập lớn.

## 9. Quy trình làm việc nhóm trên GitHub

Nhóm sử dụng Git và GitHub để quản lý phiên bản, theo dõi tiến độ và tích hợp mã nguồn.

Quy trình làm việc:

1. Mỗi thành viên phát triển phần được phân công trên branch riêng.
2. Sau khi hoàn thành, thành viên commit và push mã nguồn lên branch tương ứng.
3. Tạo Pull Request đề xuất hợp nhất vào branch `main`.
4. Nhóm trưởng kiểm tra nội dung thay đổi, rà soát và xử lý xung đột nếu có.
5. Sau khi được chấp thuận, Pull Request được merge vào branch `main`.
6. Nhóm tiến hành tích hợp, biên dịch và kiểm thử chương trình hoàn chỉnh.

Không push trực tiếp lên branch `main` khi chưa thông qua quy trình review của nhóm.

## 10. Thành viên thực hiện

| STT | Họ và tên | Vai trò |
|---|---|---|
| 1 | Phạm Lê Nhật Minh | Nhóm trưởng – Phương tiện, Factory, Chỗ đỗ, quản lý GitHub và tích hợp |
| 2 | Trần Bảo Chi | Quản lý thời gian, vé và đăng ký vé tháng |
| 3 | Nguyễn Ngọc Bảo Trang | Quản lý bảng giá, giao dịch và thống kê |
| 4 | Đàm Thị Lan Anh | Xây dựng lõi quản lý bãi xe và nghiệp vụ xe vào/ra |
| 5 | Nguyễn Đàm Hương Giang | Nhập liệu an toàn, menu và chương trình chính |

## 11. Tài liệu dự án

Báo cáo bài tập lớn trình bày chi tiết các nội dung:

- Phân tích và thiết kế hệ thống.
- Sơ đồ lớp UML và cây kế thừa.
- Cài đặt các mẫu thiết kế Factory và Strategy.
- Cài đặt chương trình và quản lý bộ nhớ.
- Kế hoạch, dữ liệu và kết quả kiểm thử.
- Quy trình làm việc nhóm và nhật ký sử dụng AI.

---

**Nhóm 8 – Chủ đề 6: Quản lý bãi đỗ xe**  
**Học phần Lập trình hướng đối tượng (INF211)**  
**Trường Đại học Sư phạm Hà Nội 2 – Tháng 12 năm 2026**
