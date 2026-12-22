# NHẬT KÝ SỬ DỤNG TRÍ TUỆ NHÂN TẠO (AI)

## 1. Thông tin chung

- **Tên dự án:** Quản lý bãi đỗ xe
- **Nhóm:** Nhóm 8 – Chủ đề 6
- **Học phần:** Lập trình hướng đối tượng (INF211)
- **Ngôn ngữ lập trình:** C++17
- **Repository:** https://github.com/phamlenhatminh/Nhom-8---Chu-de-6
- **Các công cụ AI được nhóm sử dụng:** ChatGPT, GitHub Copilot, Claude và AI Agent/Coding Agent.

Các thành viên trong nhóm đều có sử dụng công cụ AI để hỗ trợ một hoặc nhiều công việc trong quá trình thực hiện dự án. Mục đích sử dụng là tham khảo kiến thức, phân tích yêu cầu, hỗ trợ lập trình, rà soát lỗi và hoàn thiện tài liệu. AI chỉ đóng vai trò hỗ trợ; các thành viên vẫn chịu trách nhiệm kiểm tra và quyết định nội dung được đưa vào sản phẩm.

Các câu hỏi minh họa trong nhật ký này được diễn đạt lại để mô tả những nội dung nhóm đã sử dụng AI hỗ trợ, không phải bản trích xuất nguyên văn toàn bộ lịch sử trò chuyện. Nhật ký không gán một công cụ hoặc một đoạn mã cụ thể cho từng thành viên khi chưa có dữ liệu đối chiếu tương ứng.

## 2. Công cụ AI và mục đích sử dụng

### 2.1. ChatGPT

Nhóm sử dụng ChatGPT để tìm hiểu kiến thức lập trình hướng đối tượng, phân tích yêu cầu, giải thích đoạn mã, tham khảo cách thiết kế lớp, hỗ trợ xử lý lỗi và xây dựng nội dung tài liệu.

Ví dụ nội dung yêu cầu:
- Giải thích các khái niệm lớp, đối tượng, đóng gói, kế thừa, đa hình và trừu tượng hóa trong C++.
- Phân tích các chức năng cần có của chương trình quản lý bãi đỗ xe.
- Giải thích lỗi trong đoạn mã C++ và gợi ý hướng kiểm tra.
- Hướng dẫn thao tác Git, tạo branch, commit, push và trình bày nội dung bằng Markdown.

### 2.2. GitHub Copilot

Nhóm sử dụng GitHub Copilot để hỗ trợ trong quá trình viết mã, gợi ý cú pháp, hoàn thiện các đoạn lệnh và đề xuất cách xử lý một số tình huống lập trình.

Ví dụ nội dung yêu cầu:
- Gợi ý cách viết hàm hoặc đoạn mã theo cấu trúc hiện có.
- Hỗ trợ hoàn thiện điều kiện kiểm tra dữ liệu đầu vào.
- Gợi ý cách xử lý các trường hợp hợp lệ và không hợp lệ.
- Giải thích hoặc đề xuất chỉnh sửa khi mã nguồn có cảnh báo hay lỗi.

Các gợi ý của Copilot được xem xét trước khi sử dụng, không được tự động chấp nhận nếu chưa phù hợp với yêu cầu và thiết kế của chương trình.

### 2.3. Claude

Nhóm sử dụng Claude để tham khảo cách phân tích bài toán, tổ chức nội dung, giải thích thiết kế và rà soát các phương án triển khai.

Ví dụ nội dung yêu cầu:
- Phân chia bài toán thành các nhóm chức năng và thành phần có trách nhiệm riêng.
- Đề xuất cách tổ chức lớp và quan hệ giữa các lớp trong hệ thống.
- Phân tích ưu, nhược điểm của một phương án thiết kế.
- Rà soát cách diễn đạt trong tài liệu để bảo đảm rõ ràng và nhất quán.

### 2.4. AI Agent/Coding Agent

Nhóm sử dụng AI Agent/Coding Agent để hỗ trợ các tác vụ lập trình hoặc rà soát mã nguồn trong phạm vi công cụ được cấp quyền.

Ví dụ nội dung yêu cầu:
- Kiểm tra cấu trúc một số thành phần mã nguồn.
- Phân tích lỗi hoặc điểm chưa hợp lý trong đoạn mã được cung cấp.
- Đề xuất chỉnh sửa theo yêu cầu cụ thể.
- Hỗ trợ rà soát các thay đổi trước khi thành viên kiểm tra và tích hợp.

Mọi thay đổi do công cụ đề xuất hoặc thực hiện đều cần được thành viên phụ trách đọc lại, kiểm tra và xác nhận trước khi đưa vào nhánh chính.

## 3. Nội dung sử dụng AI theo các giai đoạn thực hiện dự án

### 3.1. Phân tích đề bài và xác định yêu cầu

- **Mục đích:** Làm rõ bài toán quản lý bãi đỗ xe, xác định chức năng chính và phân chia công việc thành các phần có thể triển khai.
- **Câu hỏi minh họa:** “Hãy phân tích yêu cầu của một chương trình quản lý bãi đỗ xe bằng C++17. Xác định các chức năng chính, dữ liệu cần quản lý và các quy tắc nghiệp vụ.”
- **Nội dung tham khảo:** Cách phân nhóm chức năng như quản lý xe vào, xe ra, vé lượt, vé tháng, chỗ đỗ, bảng giá, tính phí và thống kê.
- **Cách nhóm xử lý:** Nhóm đối chiếu các gợi ý với đề bài và tài liệu yêu cầu của dự án. Tên chức năng, quy tắc nghiệp vụ và phạm vi triển khai được điều chỉnh theo quyết định chung.
- **Nội dung không sử dụng:** Những chức năng mở rộng không thuộc phạm vi bài tập hoặc không cần thiết đối với phiên bản hiện tại.
- **Lý do:** Bảo đảm chương trình tập trung vào yêu cầu chính, tránh làm tăng độ phức tạp không cần thiết.

### 3.2. Tìm hiểu kiến thức lập trình hướng đối tượng

- **Mục đích:** Củng cố kiến thức OOP cần thiết để xây dựng và giải thích chương trình.
- **Câu hỏi minh họa:** “Giải thích sự khác nhau giữa lớp và đối tượng, đóng gói, kế thừa, đa hình và trừu tượng hóa trong C++.”
- **Nội dung tham khảo:** Lớp cơ sở, lớp dẫn xuất, phạm vi truy cập, hàm ảo, ghi đè phương thức và quản lý đối tượng.
- **Cách nhóm xử lý:** Nhóm sử dụng phần giải thích phù hợp để hiểu kiến thức, sau đó diễn giải lại bằng các thành phần trong bài toán quản lý bãi đỗ xe.
- **Nội dung không sử dụng:** Ví dụ hoặc cách giải thích không đúng với cú pháp C++17, không phản ánh đúng quan hệ giữa các đối tượng hoặc không phù hợp với kiến thức môn học.
- **Lý do:** Bảo đảm nội dung được sử dụng chính xác và các thành viên có thể tự giải thích khi trình bày dự án.

### 3.3. Thiết kế lớp và phân chia trách nhiệm

- **Mục đích:** Tham khảo cách tổ chức các lớp, thuộc tính, phương thức và mối quan hệ giữa các thành phần.
- **Câu hỏi minh họa:** “Đề xuất cách tổ chức các lớp cho hệ thống quản lý bãi đỗ xe bằng C++17. Hãy phân tích trách nhiệm của từng lớp và chỉ ra những chức năng có nguy cơ bị trùng lặp.”
- **Nội dung tham khảo:** Cách phân chia trách nhiệm giữa các thành phần phương tiện, thời gian, vé, bảng giá và quản lý bãi xe.
- **Cách nhóm xử lý:** Nhóm điều chỉnh tên lớp, thuộc tính, phương thức và cách các thành phần trao đổi dữ liệu theo thiết kế chung và mã nguồn thực tế.
- **Nội dung không sử dụng:** Phương án tạo quá nhiều lớp không cần thiết, làm các thành phần phụ thuộc chặt chẽ hoặc khiến nhiều lớp cùng thực hiện một trách nhiệm.
- **Lý do:** Thiết kế cần thể hiện nguyên tắc hướng đối tượng, đồng thời phù hợp với quy mô và khả năng tích hợp của dự án.

### 3.4. Hỗ trợ viết và hoàn thiện mã nguồn C++17

- **Mục đích:** Hỗ trợ thành viên trong quá trình viết mã, đọc hiểu đoạn mã và xử lý vấn đề phát sinh.
- **Câu hỏi minh họa:** “Hãy giải thích đoạn code C++17 này, kiểm tra lỗi logic và đề xuất cách sửa nhưng vẫn giữ nguyên chức năng được yêu cầu.”
- **Nội dung tham khảo:** Cú pháp C++, điều kiện, vòng lặp, hàm, cách tổ chức mã và cách xử lý dữ liệu.
- **Phạm vi liên quan:** Các thành phần quản lý phương tiện, thời gian, vé, bảng giá, bãi xe, nhập liệu an toàn, menu và chương trình chính.
- **Cách nhóm xử lý:** Thành viên đọc và hiểu gợi ý, sau đó điều chỉnh tên biến, kiểu dữ liệu, điều kiện nghiệp vụ và cách kết nối với các thành phần khác.
- **Nội dung không sử dụng:** Đoạn mã không tương thích C++17, không biên dịch được, xử lý sai nghiệp vụ, bỏ qua dữ liệu không hợp lệ hoặc làm thay đổi giao diện giữa các module khi chưa thống nhất.
- **Lý do:** Một đoạn mã có thể đúng về cú pháp nhưng vẫn sai yêu cầu hoặc không tương thích với cấu trúc tổng thể của chương trình.

### 3.5. Tham khảo Factory Pattern

- **Mục đích:** Tìm hiểu cách tổ chức việc khởi tạo đối tượng theo từng loại phương tiện.
- **Câu hỏi minh họa:** “Giải thích Factory Pattern trong C++ và cách áp dụng để tạo các loại phương tiện trong chương trình quản lý bãi đỗ xe.”
- **Nội dung tham khảo:** Tách logic khởi tạo đối tượng khỏi nơi sử dụng đối tượng và tập trung việc tạo đối tượng tại một thành phần phù hợp.
- **Cách nhóm xử lý:** Nhóm đối chiếu gợi ý với hệ thống lớp phương tiện, kiểu trả về và cách quản lý quyền sở hữu đối tượng trong mã nguồn.
- **Nội dung không sử dụng:** Cách khởi tạo sai loại phương tiện, không xử lý loại đầu vào không hợp lệ hoặc không phù hợp với cách quản lý bộ nhớ của chương trình.
- **Lý do:** Việc áp dụng mẫu thiết kế phải giúp mã nguồn rõ ràng và đúng với cấu trúc thực tế, không chỉ nhằm đưa tên mẫu thiết kế vào báo cáo.

### 3.6. Tham khảo Strategy Pattern trong tính phí

- **Mục đích:** Tìm hiểu cách tách các phương thức tính phí thành những chiến lược riêng biệt.
- **Câu hỏi minh họa:** “Giải thích Strategy Pattern và cách áp dụng để thay đổi phương thức tính phí gửi xe.”
- **Nội dung tham khảo:** Tách thuật toán tính phí khỏi thành phần quản lý bãi xe, giúp có thể thay đổi cách tính phí mà không phải sửa toàn bộ phần nghiệp vụ.
- **Cách nhóm xử lý:** Nhóm điều chỉnh công thức, mức phí, quy tắc làm tròn thời gian và cách áp dụng bảng giá theo yêu cầu của dự án.
- **Nội dung không sử dụng:** Công thức không đúng quy tắc nghiệp vụ, bỏ sót trường hợp tính phí hoặc áp dụng sai chiến lược.
- **Lý do:** Tính phí là nghiệp vụ quan trọng, ảnh hưởng trực tiếp đến giao dịch và thống kê doanh thu.

### 3.7. Kiểm tra dữ liệu đầu vào và xử lý lỗi

- **Mục đích:** Tham khảo cách kiểm tra dữ liệu và hạn chế lỗi phát sinh khi người dùng nhập thông tin.
- **Câu hỏi minh họa:** “Hãy rà soát hàm nhập liệu C++ và đề xuất cách xử lý khi người dùng nhập sai kiểu dữ liệu hoặc nhập giá trị không hợp lệ.”
- **Nội dung tham khảo:** Kiểm tra dữ liệu rỗng, sai định dạng, sai kiểu, giá trị không hợp lệ, mã vé không tồn tại và tình huống bãi xe đã đầy.
- **Cách nhóm xử lý:** Nhóm lựa chọn điều kiện kiểm tra phù hợp với quy tắc thực tế, đồng thời điều chỉnh thông báo lỗi và cách yêu cầu người dùng nhập lại.
- **Nội dung không sử dụng:** Cách kiểm tra quá chặt khiến dữ liệu hợp lệ bị từ chối hoặc kiểm tra chưa đầy đủ khiến dữ liệu sai được chấp nhận.
- **Lý do:** Chương trình cần xử lý ổn định cả dữ liệu hợp lệ và không hợp lệ.

### 3.8. Hỗ trợ kiểm thử và rà soát lỗi

- **Mục đích:** Tham khảo tình huống kiểm thử, phân tích thông báo lỗi và tìm các nguyên nhân khi chương trình hoạt động không đúng dự kiến.
- **Câu hỏi minh họa:** “Hãy đề xuất các trường hợp kiểm thử cho chức năng xe vào, xe ra và kiểm tra sức chứa bãi xe.”
- **Nội dung tham khảo:** Phân loại trường hợp kiểm thử theo dữ liệu hợp lệ, dữ liệu không hợp lệ và điều kiện biên.
- **Cách nhóm xử lý:** Nhóm tự xác định dữ liệu kiểm thử, kết quả mong đợi và thực hiện chạy chương trình để đối chiếu.
- **Nội dung không sử dụng:** Không xem kết quả AI dự đoán là kết quả chạy chương trình thực tế. Không ghi nhận một ca kiểm thử đạt nếu chưa thực hiện kiểm thử và quan sát kết quả.
- **Lý do:** AI có thể tính toán sai hoặc bỏ sót điều kiện. Kết quả kiểm thử phải dựa trên việc thực thi chương trình.
- **Ghi chú:** README của dự án có đề cập 37 trường hợp kiểm thử, ký hiệu từ KT01 đến KT37. Nhật ký này không khẳng định AI đã tạo ra toàn bộ các trường hợp đó hoặc trực tiếp thực hiện chúng.

### 3.9. Hỗ trợ tài liệu và quy trình GitHub

- **Mục đích:** Hỗ trợ trình bày tài liệu và tìm hiểu quy trình làm việc nhóm trên GitHub.
- **Câu hỏi minh họa:** “Hướng dẫn tạo branch riêng, clone repository, chuyển branch, commit và push mã nguồn lên GitHub.”
- **Nội dung tham khảo:** Cấu trúc README, cách viết Markdown, thao tác branch và quy trình cập nhật mã nguồn.
- **Cách nhóm xử lý:** Nhóm thay các ví dụ bằng tên repository, tên branch, tên tệp và quy trình thực tế đang sử dụng.
- **Nội dung không sử dụng:** Lệnh hoặc hướng dẫn không phù hợp với trạng thái repository, cũng như nội dung tài liệu không phản ánh đúng chức năng đã triển khai.
- **Lý do:** Tài liệu cần chính xác, thống nhất và có thể sử dụng trực tiếp trong quá trình làm việc nhóm.

## 4. Liên hệ với cấu trúc dự án

Dự án xây dựng chương trình quản lý bãi đỗ xe bằng C++17. Theo tài liệu giới thiệu dự án, các chức năng chính gồm quản lý xe vào và xe ra, vé lượt, vé tháng, vị trí đỗ xe, bảng giá, tính phí và thống kê.

Các kiến thức và kỹ thuật hướng đối tượng được giới thiệu trong dự án gồm đóng gói, trừu tượng hóa, kế thừa, đa hình, Factory Pattern, Strategy Pattern, RAII và `unique_ptr`.

Một số tệp mã nguồn được dùng để đối chiếu nội dung nhật ký gồm:

- `PhuongTien.h`, `PhuongTien.cpp`: thành phần liên quan đến phương tiện.
- `ThoiGian.h`, `ThoiGian.cpp`: thành phần xử lý thời gian.
- `Ve.h`, `Ve.cpp`: thành phần liên quan đến vé.
- `banggia.h`, `banggia.cpp`: thành phần bảng giá và tính phí.
- `baixe.h`, `baixe.cpp`: thành phần quản lý bãi xe.
- `nhaplieuantoan.h`, `nhaplieuantoan.cpp`: thành phần hỗ trợ nhập liệu an toàn.
- `menu.cpp`, `main.cpp`: menu và điểm bắt đầu chương trình.
- `PROJECT_REQUIREMENTS.md`, `README.md`: tài liệu yêu cầu và giới thiệu dự án.

Danh sách trên dùng để liên hệ nội dung AI hỗ trợ với các thành phần của dự án; không có nghĩa là tất cả các tệp đều được AI tạo ra hoặc chỉnh sửa. Muốn xác định chính xác tệp nào có sử dụng gợi ý AI, nhóm cần đối chiếu lịch sử làm việc, thay đổi mã nguồn và commit của từng thành viên.

## 5. Nguyên tắc đánh giá và sử dụng kết quả từ AI

Nhóm thực hiện việc xem xét kết quả AI theo các bước sau:

1. Xác định câu trả lời có giải quyết đúng yêu cầu của đề bài và quy tắc nghiệp vụ hay không.
2. Đối chiếu kiến thức và cú pháp với nội dung môn học, đặc biệt là chuẩn C++17.
3. Kiểm tra khả năng tương thích với cấu trúc lớp, giao diện hàm và các module khác.
4. Đọc hiểu mã nguồn được đề xuất trước khi đưa vào chương trình.
5. Biên dịch và chạy thử với dữ liệu phù hợp để kiểm tra kết quả.
6. Chỉ tiếp nhận phần nội dung đã được thành viên xem xét và xác nhận.
7. Chỉnh sửa hoặc loại bỏ đề xuất nếu phát hiện sai sót, thiếu trường hợp xử lý hoặc không phù hợp với thiết kế.

Những lý do chính khiến nhóm chỉnh sửa hoặc không sử dụng đề xuất của AI gồm: không đúng yêu cầu nghiệp vụ; không tương thích với cấu trúc chương trình; không biên dịch theo chuẩn C++17; thiếu kiểm tra dữ liệu; có nguy cơ gây lỗi quản lý bộ nhớ; làm tăng độ phức tạp không cần thiết; hoặc chưa được kiểm chứng bằng chạy thử.

## 6. Phân công công việc và trách nhiệm kiểm tra

Theo nội dung phân công của dự án, các thành viên phụ trách những phần việc sau:

- **Phạm Lê Nhật Minh:** Nhóm trưởng; phụ trách mô hình phương tiện, Factory, chỗ đỗ, quản lý GitHub và tích hợp. Thành viên chịu trách nhiệm kiểm tra các đề xuất liên quan đến mô hình phương tiện, khởi tạo đối tượng và khả năng tương thích khi tích hợp.
- **Trần Bảo Chi:** Phụ trách thời gian, vé, vé lượt, vé tháng và đăng ký vé tháng. Thành viên chịu trách nhiệm kiểm tra dữ liệu thời gian, trạng thái vé, thời hạn và quy tắc nghiệp vụ liên quan.
- **Nguyễn Ngọc Bảo Trang:** Phụ trách bảng giá, giao dịch và thống kê. Thành viên chịu trách nhiệm kiểm tra thuật toán tính phí, dữ liệu giao dịch, doanh thu và kết quả thống kê.
- **Đàm Thị Lan Anh:** Phụ trách lõi quản lý bãi xe, xử lý xe vào/ra, cấp và giải phóng chỗ đỗ. Thành viên chịu trách nhiệm kiểm tra sức chứa, điều kiện tiếp nhận, tra cứu vé và cập nhật trạng thái chỗ đỗ.
- **Nguyễn Đàm Hương Giang:** Phụ trách nhập liệu an toàn, menu và chương trình chính. Thành viên chịu trách nhiệm kiểm tra luồng nhập liệu, xử lý dữ liệu sai, điều hướng menu và luồng chạy chương trình.

Việc phân công trên thể hiện trách nhiệm kiểm tra theo module, không có nghĩa mỗi thành viên chỉ sử dụng một công cụ AI nhất định. Các thành viên đều có thể sử dụng nhiều công cụ tùy theo nhu cầu. Người phụ trách module cần hiểu và xác nhận những thay đổi liên quan đến phần việc của mình trước khi tích hợp.

## 7. Hạn chế và trách nhiệm của nhóm

Nhóm nhận thức rằng công cụ AI có thể đưa ra thông tin chưa chính xác, đề xuất mã nguồn không phù hợp với phiên bản hiện tại hoặc tạo ra đoạn mã đúng cú pháp nhưng sai logic nghiệp vụ. AI cũng có thể đề xuất giải pháp phức tạp hơn mức cần thiết hoặc không thống nhất với kiến trúc đã lựa chọn.

Vì vậy, nhóm không sử dụng câu trả lời của AI như căn cứ duy nhất để kết luận chương trình đúng. Mã nguồn và tài liệu được đưa vào sản phẩm phải được thành viên xem xét, chỉnh sửa và kiểm tra. Nhóm cũng không sử dụng câu trả lời AI thay cho kết quả biên dịch, chạy thử hoặc kiểm thử thực tế.

Các thành viên có trách nhiệm bảo vệ thông tin truy cập repository, không đưa mật khẩu, token hoặc thông tin nhạy cảm vào nội dung yêu cầu gửi cho công cụ AI.

Trách nhiệm cuối cùng đối với mã nguồn, tài liệu, kết quả kiểm thử và sản phẩm nộp cho giảng viên thuộc về các thành viên Nhóm 8.

## 8. Kết luận

Trong quá trình thực hiện dự án Quản lý bãi đỗ xe, Nhóm 8 đã sử dụng ChatGPT, GitHub Copilot, Claude và AI Agent/Coding Agent để hỗ trợ tìm hiểu kiến thức, phân tích yêu cầu, thiết kế, lập trình, rà soát lỗi, kiểm thử và xây dựng tài liệu.

Nhóm xem AI là công cụ hỗ trợ tham khảo, không thay thế việc học tập, phân tích và kiểm tra của thành viên. Các nội dung được đề xuất chỉ được sử dụng khi phù hợp với yêu cầu dự án và đã được thành viên xem xét. Những nội dung không chính xác, không tương thích hoặc chưa được kiểm chứng sẽ được chỉnh sửa hoặc loại bỏ.

Nhóm chịu trách nhiệm về tính chính xác, tính trung thực và chất lượng của sản phẩm cuối cùng.

**Nhóm 8 – Chủ đề 6: Quản lý bãi đỗ xe**  
**Học phần:** Lập trình hướng đối tượng (INF211)  
**Repository:** https://github.com/phamlenhatminh/Nhom-8---Chu-de-6
