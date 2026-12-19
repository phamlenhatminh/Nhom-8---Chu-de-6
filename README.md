# QUẢN LÝ BÃI ĐỖ XE

Bài tập lớn môn **Lập trình hướng đối tượng**. Chương trình C++17 mô phỏng các nghiệp vụ cơ bản của một bãi đỗ xe; các chức năng đang được phát triển theo phân công của nhóm.

## Chức năng dự kiến

- Tiếp nhận xe vào và xử lý xe ra, tính phí.
- Quản lý vé lượt và đăng ký vé tháng.
- Xem sơ đồ chỗ đỗ và theo dõi mức sử dụng bãi.
- Thay đổi chiến lược tính phí.
- Thống kê doanh thu và mức độ sử dụng bãi xe.

## Kiến thức áp dụng

Đóng gói, kế thừa, đa hình, Factory Pattern và Strategy Pattern.

## Cấu trúc dự án

```text
include/       Khai báo giao diện và lớp dùng chung
src/           Mã nguồn, chia theo vehicle, ticket, pricing, parking, statistics
docs/          Thiết kế lớp, phân công và ca kiểm thử
README.md
PROJECT_REQUIREMENTS.md
```

Trong workspace hiện tại, chương trình chính đang ở `baidoxe.cpp`; cấu trúc module ở trên là cấu trúc mục tiêu để nhóm tổ chức mã trong quá trình phát triển.

## Biên dịch và chạy

Yêu cầu trình biên dịch hỗ trợ C++17. Với GCC:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic baidoxe.cpp -o baidoxe
./baidoxe
```

Trong VS Code hiện tại, có thể dùng tác vụ build đã cấu hình bằng `Ctrl+Shift+B`; cấu hình này phụ thuộc đường dẫn MSYS2 trên máy đang dùng.

## Đóng góp

Mỗi thành viên làm việc trên branch được phân công, tạo Pull Request vào `develop` và chờ trưởng nhóm review, chấp thuận trước khi merge. Không push trực tiếp lên `main` hoặc `develop`. Quy trình và tiêu chí chi tiết nằm trong [PROJECT_REQUIREMENTS.md](PROJECT_REQUIREMENTS.md).

## Phân công

| Branch | Phạm vi |
|---|---|
| `feature/member-1-vehicle` | Phương tiện và Factory |
| `feature/member-2-ticket` | Vé gửi xe |
| `feature/member-3-pricing` | Chiến lược tính phí |
| `feature/member-4-parking` | Bãi xe, chỗ đỗ, xe vào/ra |
| `feature/member-5-statistics-menu` | Menu, nhập liệu, thống kê và luồng tổng thể |
