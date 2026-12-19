# Danh sách ca kiểm thử cần thực hiện

Các ca dưới đây là tiêu chí cần kiểm tra khi chức năng tương ứng được cài đặt; danh sách không khẳng định những ca đã chạy.

| Khu vực | Ca kiểm tra | Kết quả mong đợi |
|---|---|---|
| Phương tiện | Tạo từng loại qua factory | Đúng lớp cụ thể và kích thước chiếm chỗ |
| Đa hình | Gọi `kichThuocChiem()` qua tham chiếu cơ sở | Nhận đúng hành vi của loại xe |
| Bãi xe | Xe vào khi đủ chỗ / khi không đủ chỗ | Chấp nhận đúng trường hợp, không vượt sức chứa |
| Bãi xe | Xe rời bãi | Chỗ đã chiếm được giải phóng |
| Vé | Mã vé đúng, không tồn tại, không khớp xe, vé hết hạn | Chỉ vé hợp lệ và đúng xe mới hoàn tất nghiệp vụ |
| Tính phí | Theo giờ, cố định theo lượt, bậc thang | Kết quả theo quy tắc đã thống nhất; xử lý thời lượng biên |
| Strategy | Thay chiến lược khi chương trình đang chạy | Giao dịch tiếp theo dùng chiến lược mới |
| Menu | Dữ liệu rỗng, chữ ở trường số, ngoài phạm vi, lựa chọn sai | Báo lỗi phù hợp và cho nhập lại an toàn |
| Thống kê | Doanh thu theo ngày, mức sử dụng theo giờ | Tổng hợp đúng dữ liệu giao dịch |
| Tích hợp | Luồng xe vào, xuất vé, xe ra và tính phí | Dữ liệu giữa các module nhất quán |
