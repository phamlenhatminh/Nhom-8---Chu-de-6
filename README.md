# QUẢN LÝ BÃI ĐỖ XE

**Bài tập lớn môn Lập trình hướng đối tượng (OOP)**

## 1. Giới thiệu đề tài

Dự án xây dựng chương trình **Quản lý bãi đỗ xe** bằng ngôn ngữ C++, áp dụng các kiến thức lập trình hướng đối tượng để mô phỏng hoạt động quản lý phương tiện ra vào bãi xe.

Chương trình hỗ trợ quản lý các loại phương tiện gồm xe máy, xe điện và ô tô; kiểm soát số lượng chỗ đỗ; quản lý vé gửi xe theo lượt và vé tháng; tính phí gửi xe theo nhiều phương thức khác nhau; đồng thời thống kê doanh thu và tình hình sử dụng bãi đỗ.

Dự án được thực hiện theo hình thức làm việc nhóm, sử dụng GitHub để quản lý mã nguồn và phối hợp tích hợp các phần chương trình.

## 2. Mục tiêu đề tài

- Vận dụng kiến thức lập trình hướng đối tượng vào giải quyết một bài toán thực tế.
- Xây dựng hệ thống quản lý phương tiện ra vào bãi đỗ xe.
- Áp dụng tính kế thừa, đa hình, trừu tượng hóa và đóng gói trong thiết kế chương trình.
- Tổ chức mã nguồn thành các lớp và module có chức năng rõ ràng.
- Xây dựng chương trình có khả năng kiểm tra dữ liệu đầu vào, xử lý ngoại lệ và thống kê thông tin.

## 3. Chức năng chính

### 3.1. Quản lý phương tiện

- Hỗ trợ ba loại phương tiện: xe máy, xe điện và ô tô.
- Quản lý thông tin phương tiện và số lượng chỗ đỗ tương ứng.
- Sử dụng Factory để khởi tạo đối tượng phương tiện.
- Hiển thị sơ đồ bãi đỗ và trạng thái các vị trí.

### 3.2. Quản lý xe ra vào

- Tiếp nhận phương tiện vào bãi.
- Kiểm tra sức chứa và số chỗ đỗ còn trống.
- Ghi nhận thời điểm phương tiện vào và ra.
- Kiểm tra thông tin vé khi phương tiện rời bãi.
- Cập nhật trạng thái chỗ đỗ sau mỗi giao dịch.

### 3.3. Quản lý vé gửi xe

Chương trình hỗ trợ hai hình thức gửi xe:

- **Vé lượt:** Áp dụng cho khách gửi xe theo từng lượt, tính phí khi phương tiện ra khỏi bãi.
- **Vé tháng:** Cho phép đăng ký sử dụng dịch vụ trong thời hạn 30 ngày. Khi vé còn hiệu lực, phương tiện được miễn phí trong thời gian đăng ký; nếu quá hạn, phần thời gian vượt quá được tính phí theo bảng giá hiện hành.

### 3.4. Quản lý bảng giá

Chương trình cung cấp ba phương thức tính phí:

- **Theo giờ:** Tính phí dựa trên số giờ gửi xe.
- **Theo lượt:** Tính mức phí cố định cho mỗi lượt gửi.
- **Bậc thang:** Tính phí theo các mức thời gian khác nhau.

Người quản lý có thể lựa chọn phương thức tính phí áp dụng cho các giao dịch.

### 3.5. Thống kê và báo cáo

- Thống kê số lượt phương tiện đã gửi.
- Theo dõi doanh thu từ hoạt động gửi xe.
- Thống kê tình hình sử dụng chỗ đỗ.
- Hiển thị thông tin tổng quan về hoạt động của bãi xe.

### 3.6. Kiểm tra dữ liệu và xử lý ngoại lệ

- Kiểm tra dữ liệu nhập từ bàn phím.
- Kiểm tra định dạng thời gian.
- Kiểm tra các giá trị số hợp lệ.
- Xử lý trường hợp dữ liệu nhập không đúng định dạng.
- Xử lý tình huống kết thúc luồng nhập và các ngoại lệ phát sinh trong chương trình.

## 4. Quy tắc nghiệp vụ

| Nội dung | Quy định |
|---|---|
| Sức chứa mặc định | 20 ô quy ước |
| Xe máy | Chiếm 1 ô |
| Xe điện | Chiếm 1 ô |
| Ô tô | Chiếm 4 ô |
| Thời hạn vé tháng | 30 ngày |
| Giá vé tháng | 150.000 VNĐ/ô/30 ngày |
| Giá theo giờ | 5.000 VNĐ/giờ/ô |
| Giá theo lượt | 10.000 VNĐ/lượt/ô |
| Giá bậc thang | 8.000 VNĐ cho giờ đầu, 3.000 VNĐ cho mỗi giờ tiếp theo/ô |

**Một số quy định bổ sung:**

- Thời gian được nhập theo định dạng `YYYY-MM-DD HH:MM`.
- Các giao dịch phải được nhập theo thứ tự thời gian không giảm.
- Thời gian gửi xe được làm tròn lên theo giờ và tối thiểu tính 1 giờ.
- Phí gửi xe được tính theo số ô quy ước mà phương tiện chiếm dụng.
- Đối với vé tháng hết hạn, phần thời gian vượt quá thời hạn đăng ký được tính phí theo bảng giá đang áp dụng.

## 5. Công nghệ và công cụ sử dụng

- **Ngôn ngữ lập trình:** C++.
- **Chuẩn ngôn ngữ:** C++17.
- **Mô hình lập trình:** Lập trình hướng đối tượng (OOP).
- **Trình biên dịch:** GCC/G++.
- **Quản lý mã nguồn:** Git và GitHub.
- **Công cụ hỗ trợ:** Visual Studio Code và các môi trường lập trình C++ tương thích.

## 6. Kiến trúc và cấu trúc dự án

Dự án được thiết kế theo hướng đối tượng, phân chia thành các lớp và module theo chức năng. Các thành phần chính bao gồm quản lý phương tiện, quản lý vé, tính phí, quản lý bãi xe, kiểm tra dữ liệu và giao diện menu.

### 6.1. Cấu trúc thư mục

```text
Nhom-8---Chu-de-6/
│
├── docs/                       # Tài liệu của dự án
│
├── .gitignore                  # Các tệp và thư mục không đưa lên Git
├── PROJECT_REQUIREMENTS.md     # Mô tả yêu cầu đề tài
├── README.md                   # Tài liệu giới thiệu dự án
│
├── PhuongTien.h                # Khai báo các lớp phương tiện
├── PhuongTien.cpp              # Cài đặt lớp phương tiện, Factory, ChoDo
│
├── ThoiGian.h                  # Khai báo lớp thời gian
├── ThoiGian.cpp                # Cài đặt xử lý thời gian
│
├── Ve.h                        # Khai báo các loại vé và đăng ký
├── Ve.cpp                      # Cài đặt quản lý vé
│
├── banggia.h                   # Khai báo các lớp bảng giá
├── banggia.cpp                 # Cài đặt các phương thức tính phí
│
├── baixe.h                     # Khai báo lớp quản lý bãi xe
├── baixe.cpp                   # Cài đặt các chức năng quản lý bãi xe
│
├── nhaplieuantoan.h            # Khai báo các hàm nhập liệu an toàn
├── nhaplieuantoan.cpp          # Cài đặt kiểm tra và xử lý dữ liệu nhập
│
├── menu.cpp                    # Các chức năng menu của chương trình
├── main.cpp                    # Hàm main và điểm bắt đầu chương trình
│
└── baidoxe_ban_final.cpp       # Phiên bản mã nguồn tổng hợp
```

### 6.2. Các module chính

| Module | Chức năng |
|---|---|
| `PhuongTien` | Xây dựng hệ thống lớp phương tiện, Factory và quản lý chỗ đỗ |
| `ThoiGian` | Xử lý và kiểm tra thông tin thời gian |
| `Ve` | Quản lý vé lượt, vé tháng và đăng ký vé |
| `banggia` | Xây dựng các phương thức tính phí gửi xe |
| `baixe` | Quản lý hoạt động của bãi xe, phương tiện ra vào và thống kê |
| `nhaplieuantoan` | Kiểm tra dữ liệu nhập và xử lý lỗi |
| `menu` | Xây dựng các menu chức năng |
| `main` | Khởi tạo chương trình và điều hướng các chức năng |

### 6.3. Các nguyên lý lập trình hướng đối tượng được áp dụng

**Tính đóng gói (Encapsulation)**

Các thuộc tính và phương thức được tổ chức bên trong từng lớp, giúp quản lý dữ liệu và chức năng của đối tượng.

**Tính kế thừa (Inheritance)**

- Lớp `PhuongTien` là lớp cơ sở trừu tượng.
- Các lớp `XeHaiBanh` và `XeOTo` kế thừa từ `PhuongTien`.
- Lớp `XeMay` kế thừa từ `XeHaiBanh`.
- Lớp `XeDien` kế thừa từ `XeMay`.

**Tính đa hình (Polymorphism)**

Sử dụng các phương thức ảo để xử lý các loại phương tiện và phương thức tính phí khác nhau thông qua lớp cơ sở.

**Tính trừu tượng (Abstraction)**

Sử dụng các lớp cơ sở trừu tượng như `PhuongTien` và `BangGia` để định nghĩa những đặc điểm và hành vi chung, đồng thời cho phép các lớp dẫn xuất triển khai chi tiết.

**Các mẫu thiết kế (Design Patterns)**

- **Factory Pattern:** Hỗ trợ khởi tạo các đối tượng phương tiện.
- **Strategy Pattern:** Cho phép thay đổi phương thức tính phí thông qua các lớp `TheoGio`, `TheoLuot` và `BacThang`.

## 7. Hướng dẫn biên dịch và chạy chương trình

### 7.1. Yêu cầu

- Máy tính đã cài đặt trình biên dịch G++ hỗ trợ C++17.
- Có thể sử dụng Terminal, Command Prompt hoặc Terminal tích hợp trong Visual Studio Code.

### 7.2. Biên dịch phiên bản mã nguồn tổng hợp

Mở Terminal tại thư mục chứa dự án và thực hiện lệnh:

```bash
g++ -std=c++17 -Wall baidoxe_ban_final.cpp -o parking
```

### 7.3. Chạy chương trình

**Trên Windows:**

```bash
parking.exe
```

**Trên Linux/macOS:**

```bash
./parking
```

Sau khi chạy, chương trình hiển thị menu chính. Người dùng lựa chọn chức năng tương ứng để thực hiện các thao tác quản lý bãi đỗ xe.

*Lưu ý: Dự án có cả các tệp mã nguồn được phân chia theo module và tệp mã nguồn tổng hợp. Hướng dẫn trên áp dụng cho phiên bản tổng hợp `baidoxe_ban_final.cpp`.*

## 8. Phân công công việc các thành viên

Dự án được thực hiện bởi 5 thành viên. Mỗi thành viên phụ trách một nhóm chức năng, sau đó phối hợp tích hợp và hoàn thiện chương trình.

| STT | Thành viên | Nội dung phụ trách |
|---|---|---|
| 1 | **Phạm Lê Nhật Minh** | Xây dựng hệ thống lớp phương tiện, Factory, quản lý chỗ đỗ; xây dựng sơ đồ bãi xe, menu chính và hàm `main()`; quản lý GitHub, tích hợp mã nguồn và tổng hợp báo cáo. |
| 2 | **Trần Bảo Chi** | Xây dựng lớp thời gian, hệ thống vé lượt, vé tháng, đăng ký vé và chức năng quản lý vé tháng. |
| 3 | **Nguyễn Ngọc Bảo Trang** | Xây dựng hệ thống bảng giá, các phương thức tính phí, giao dịch, lượt đỗ; xây dựng chức năng quản lý giá và thống kê doanh thu. |
| 4 | **Đàm Thị Lan Anh** | Xây dựng lớp `BaiXe`, xử lý hoạt động xe vào, xe ra, quản lý vé, kiểm tra sức chứa và phân bổ, giải phóng chỗ đỗ. |
| 5 | **Nguyễn Đàm Hương Giang** | Xây dựng các hàm nhập liệu an toàn, kiểm tra tính hợp lệ của dữ liệu, xử lý lỗi nhập và ngoại lệ liên quan đến luồng nhập. |

## 9. Quản lý mã nguồn và phối hợp nhóm

Nhóm sử dụng Git và GitHub để quản lý quá trình phát triển chương trình.

Các hoạt động chính:

- Phân chia chức năng cho từng thành viên.
- Phát triển và hoàn thiện các module theo nhiệm vụ được giao.
- Sử dụng Git để theo dõi lịch sử thay đổi mã nguồn.
- Tích hợp các phần chương trình thành hệ thống thống nhất.
- Kiểm tra và chỉnh sửa các lỗi phát sinh trong quá trình tích hợp.
- Hoàn thiện mã nguồn và tài liệu báo cáo của dự án.

**Kho lưu trữ mã nguồn:**  
[GitHub – Nhóm 8: Quản lý bãi đỗ xe](https://github.com/phamlenhatminh/Nhom-8---Chu-de-6)

## 10. Kết luận

Thông qua đề tài Quản lý bãi đỗ xe, nhóm đã vận dụng các kiến thức lập trình hướng đối tượng để xây dựng một chương trình quản lý có cấu trúc rõ ràng, đáp ứng các yêu cầu cơ bản của bài toán.

Quá trình thực hiện giúp các thành viên củng cố kiến thức về xây dựng lớp và đối tượng, kế thừa, đa hình, trừu tượng hóa, đóng gói và áp dụng một số mẫu thiết kế trong C++. Bên cạnh đó, các thành viên còn có cơ hội rèn luyện kỹ năng phân tích bài toán, tổ chức mã nguồn, làm việc nhóm và sử dụng GitHub trong phát triển phần mềm.

---

**NHÓM 8 – CHỦ ĐỀ 6: QUẢN LÝ BÃI ĐỖ XE**  
*Bài tập lớn môn Lập trình hướng đối tượng*
