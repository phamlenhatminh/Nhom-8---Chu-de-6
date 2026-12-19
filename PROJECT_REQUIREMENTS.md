# Yêu cầu và quy trình dự án

## 1. Mô tả bài toán

Xây dựng chương trình quản lý bãi đỗ xe bằng C++17. Chương trình cần hỗ trợ tiếp nhận và trả xe, quản lý vé, tính phí, quản lý sức chứa, thay đổi bảng giá và tổng hợp số liệu. Đây là đặc tả cho quá trình phát triển; không xem chức năng nào là hoàn thành nếu chưa được cài đặt và kiểm tra.

## 2. Thiết kế hướng đối tượng

- `PhuongTien` là lớp trừu tượng. Các lớp `XeHaiBanh`, `XeMay`, `XeDien`, `XeOTo` cài đặt phương thức ảo `kichThuocChiem()`.
- `PhuongTienFactory` tạo đối tượng phương tiện theo loại được yêu cầu.
- `Ve` là lớp trừu tượng; `VeLuot` và `VeThang` lưu thông tin phù hợp với từng loại vé. Mã vé phải được dùng để đối chiếu phương tiện khi xe ra; vé cần kiểm tra tính hợp lệ và thời gian vào.
- `BangGia` là giao diện chiến lược tính phí. Cần có cách tính theo giờ, phí cố định theo lượt và phí bậc thang. Có thể thay đổi chiến lược khi chương trình đang chạy.
- `ChoDo` biểu diễn chỗ đỗ. `BaiXe` quản lý phương tiện và sức chứa; dùng `vector<unique_ptr<...>>` khi lưu sở hữu đối tượng. Việc tính số chỗ dựa trên đa hình `kichThuocChiem()`, không phân loại phương tiện bằng `if/else` hoặc `switch` trong `BaiXe`.
- Dữ liệu thành viên được đóng gói; quan hệ kế thừa và các phương thức ảo phải thể hiện rõ hợp đồng giữa các module.

## 3. Menu, dữ liệu và nghiệp vụ

- Menu chính và từng lựa chọn được tách thành hàm riêng.
- Đọc dữ liệu theo dòng bằng `getline` và chuyển đổi có kiểm tra. Xử lý chuỗi rỗng, chữ ở trường số, số ngoài phạm vi và dữ liệu sai định dạng mà không làm hỏng trạng thái nhập.
- Xử lý xe vào/ra, chỗ trống, giải phóng sức chứa khi xe rời bãi, vé và phí tương ứng.
- Hỗ trợ đăng ký vé tháng, xem sơ đồ chỗ đỗ, thay đổi bảng giá, thống kê doanh thu theo ngày và mức sử dụng bãi theo giờ.
- Các module thống nhất interface công khai trước khi tích hợp. Không tạo lớp trùng chức năng hoặc tự đổi tên phương thức công khai của module khác khi chưa trao đổi.

## 4. Cấu trúc repository

```text
README.md
PROJECT_REQUIREMENTS.md
.gitignore
include/
src/main.cpp
src/vehicle/
src/ticket/
src/pricing/
src/parking/
src/statistics/
docs/CLASS_DESIGN.md
docs/TEAM_ASSIGNMENT.md
docs/TEST_CASES.md
```

Có thể điều chỉnh vị trí file khi cần, nhưng phải giữ phân chia module rõ ràng và thông báo cho nhóm. Không cần tạo file code rỗng cho mọi lớp ngay từ đầu.

## 5. Phân công và phạm vi

| Thành viên / branch | Nhiệm vụ | Phạm vi file dự kiến |
|---|---|---|
| 1 / `feature/member-1-vehicle` | `PhuongTien`, `XeHaiBanh`, `XeMay`, `XeDien`, `XeOTo`, `PhuongTienFactory`; kiểm tra kế thừa và đa hình | `include/PhuongTien*.h`, `include/Xe*.h`, `src/vehicle/` |
| 2 / `feature/member-2-ticket` | `Ve`, `VeLuot`, `VeThang`, mã vé, thời gian vào, kiểm tra hợp lệ và đối chiếu xe | `include/Ve*.h`, `src/ticket/` |
| 3 / `feature/member-3-pricing` | `BangGia`, tính theo giờ, phí lượt cố định, phí bậc thang, thay chiến lược khi chạy | `include/BangGia.h`, `src/pricing/` |
| 4 / `feature/member-4-parking` | `ChoDo`, `BaiXe`, quản lý sức chứa, xe vào/ra và giải phóng chỗ | `include/ChoDo.h`, `include/BaiXe.h`, `src/parking/` |
| 5 / `feature/member-5-statistics-menu` | Menu, nhập liệu an toàn, thống kê, tích hợp và kiểm tra luồng tổng thể | `src/main.cpp`, `src/statistics/` |

Các file dùng chung hoặc thay đổi interface phải được trao đổi, review với thành viên liên quan trước khi tích hợp.

## 6. Quy định branch

Repository có đúng 7 branch làm việc:

- `main`: README, đặc tả dự án và phiên bản đã được nhóm xác nhận hoàn chỉnh. Không phát triển tính năng trực tiếp trên branch này.
- `develop`: nhánh tích hợp, chứa phiên bản đang phát triển đã được trưởng nhóm review và chấp thuận.
- Năm branch thành viên: `feature/member-1-vehicle`, `feature/member-2-ticket`, `feature/member-3-pricing`, `feature/member-4-parking`, `feature/member-5-statistics-menu`.

**MỌI THÀNH VIÊN BẮT BUỘC CODE TRÊN BRANCH CÁ NHÂN. CHỈ ĐƯỢC MERGE VÀO DEVELOP SAU KHI TRƯỞNG NHÓM REVIEW VÀ CHẤP THUẬN. NGHIÊM CẤM MERGE CODE TRỰC TIẾP VÀO MAIN.**

## 7. Quy trình làm việc và Pull Request

1. Cập nhật tham chiếu và lấy thay đổi mới nhất từ `develop`.
2. Chuyển sang branch cá nhân đã được phân công, đồng bộ branch đó với `develop` khi cần.
3. Cài đặt chức năng, tự kiểm tra các trường hợp liên quan và commit thay đổi có phạm vi rõ ràng.
4. Push branch cá nhân lên GitHub.
5. Mở Pull Request với base là `develop` và compare là branch cá nhân tương ứng.
6. Trưởng nhóm kiểm tra mã nguồn, chức năng, lỗi, tiêu chí kiểm thử và khả năng tương thích với module khác; yêu cầu sửa nếu cần.
7. Chỉ trưởng nhóm chấp thuận và merge Pull Request vào `develop`.
8. Thành viên đồng bộ branch cá nhân với `develop` trước nhiệm vụ tiếp theo.

Không tạo Pull Request từ branch thành viên vào `main`; không tự merge branch vào `develop`; không push trực tiếp lên `main` hoặc `develop`. Conflict phải được xử lý trên branch cá nhân rồi cập nhật Pull Request.

### Commit

Commit message ngắn, mô tả thay đổi, ví dụ `feat: add vehicle classes`, `fix: validate parking space`, `docs: update project requirements`. Tránh các message chung chung như `update`, `fix`, `test`, `final` hoặc `code`.

Không commit file thực thi `.exe`, object `.o`, thư mục build hoặc file tạm không cần thiết.

## 8. Bảo vệ branch và phát hành

Trong GitHub Settings, cấu hình Rulesets hoặc Branch protection rules cho `main` và `develop`:

- Chặn force push và xóa branch.
- Với `main`, yêu cầu Pull Request và ít nhất một review trước khi merge; chỉ trưởng nhóm thực hiện phát hành từ `develop` sau khi nhóm kiểm thử và xác nhận.
- Với `develop`, hạn chế quyền ghi trực tiếp; yêu cầu thay đổi đi qua Pull Request và chỉ trưởng nhóm được chấp thuận/merge theo quy trình nhóm.
- Không coi branch đã được bảo vệ cho đến khi kiểm tra được ruleset đang có hiệu lực. Khả năng áp dụng tùy quyền quản trị và gói GitHub.

## 9. Kiểm thử và nghiệm thu

- Kiểm tra lớp trừu tượng, kế thừa, đa hình, Factory và khả năng hoán đổi Strategy.
- Kiểm tra xe vào/ra, vé không hợp lệ, mã vé không khớp, bãi đầy/không đủ chỗ và giải phóng chỗ.
- Kiểm tra các chiến lược tính phí, vé tháng, thay đổi bảng giá và thống kê ngày/giờ.
- Kiểm tra nhập rỗng, sai kiểu, ngoài phạm vi và các lựa chọn menu không hợp lệ.
- Kiểm tra tích hợp luồng chính, biên dịch C++17 và review các thay đổi trước khi chấp nhận PR.
- Chỉ phát hành lên `main` khi nhóm đã hoàn tất kiểm thử và xác nhận sản phẩm.
