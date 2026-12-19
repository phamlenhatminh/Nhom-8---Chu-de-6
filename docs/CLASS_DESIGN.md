# Thiết kế lớp (bản thống nhất ban đầu)

Tài liệu này ghi nhận các trách nhiệm và quan hệ dự kiến để thành viên thống nhất interface trước khi cài đặt. Kiểu dữ liệu và chữ ký phương thức cụ thể cần được nhóm chốt trong Pull Request thiết kế.

```text
PhuongTien (abstract)
├── XeHaiBanh (abstract hoặc lớp cơ sở dùng chung)
│   ├── XeMay
│   └── XeDien
└── XeOTo

PhuongTienFactory  -- tạo --> PhuongTien

Ve (abstract)
├── VeLuot
└── VeThang

BangGia (strategy interface)
├── tính theo giờ
├── phí cố định theo lượt
└── tính theo bậc thang

BaiXe -- quản lý --> ChoDo và các phương tiện đang gửi
```

`PhuongTien` cung cấp `kichThuocChiem()` dạng ảo để mỗi loại phương tiện xác định sức chứa cần dùng. `BaiXe` chỉ gọi interface đa hình này. `Ve` giữ mã vé và thông tin cần để đối chiếu xe. Bộ tính phí nhận các dữ liệu nghiệp vụ cần thiết và trả kết quả theo hợp đồng thống nhất. Tránh để menu phụ thuộc trực tiếp vào chi tiết cài đặt của các lớp nghiệp vụ.
