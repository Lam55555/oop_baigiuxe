# Phân công nhiệm vụ Đồ án OOP C++ — Bãi giữ xe thông minh (5 SV)

Tài liệu tổng hợp kế hoạch làm lại từ đầu theo `Group_Project.pdf` (không dùng lại code cũ đã gửi). Mỗi thành viên sở hữu **1–2 class**, **1 chức năng mở rộng**, và tham gia đầy đủ phần làm chung (D1–D5).

## 1. Quy tắc & thứ tự triển khai chung
- **Bước 0 (cả nhóm)**: Chốt interface/header (`BienSoXe.h`, `Xe.h`, `VeXe.h`, `BaiDoXe.h`, `BaoCaoThongKe.h`, `LuuTruFile.h`) và vẽ Class Diagram nháp (D2).
- **Thứ tự code**: **SV 1 → SV 2 → SV 3 → SV 4 → SV 5**.
- **Nguyên tắc bắt buộc (YC1–YC3 & Mục 13.1)**:
  - Thuộc tính `private`/`protected`, validate ngay từ constructor và hàm cập nhật.
  - Tách biệt nghiệp vụ khỏi `cin`/`cout` trong `main.cpp`.
  - Đa hình thực chất qua lớp cha trừu tượng `Xe` (`virtual`, `override`, `virtual ~Xe()`); **không** dùng `if/switch` theo loại xe để tính phí.
  - Không có vị trí "chỉ làm Word/PowerPoint".

## 2. Bảng phân công chi tiết (5 thành viên)

| Thành viên | Class / File sở hữu | Yêu cầu cốt lõi (YC1–YC3 & Đề bài) | Chức năng mở rộng (9.1) | Không làm / Ranh giới | Câu hỏi vấn đáp trọng tâm (D5) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **SV 1** | `BienSoXe`, `Xe` (abstract + `virtual ~Xe()`), `XeDap`, `XeMay`, `Oto` | YC3 (đa hình `tinhPhi()`, `override`), YC1 (hợp lệ khi tạo) | Chuẩn hóa & kiểm tra định dạng biển số theo loại xe (xe đạp cho phép không biển/mã tạm) | Không giữ danh sách vé, không check trùng toàn bãi, không có `cin`/`cout` menu | Cơ chế `virtual`/`override`/destructor; hậu quả khi bỏ `virtual`; cách thêm loại xe mới |
| **SV 2** | `VeXe` (`.h`/`.cpp`) | YC1 (trạng thái `dangGui`, `thoiGianVao`/`Ra`), YC2 (composition với `Xe`) | Tìm kiếm & lọc vé đa tiêu chí (mã vé, biển số, loại xe, trạng thái) | Không quản lý tổng slot, không xóa/thêm danh sách tổng, không đọc/ghi file | Quan hệ `VeXe`–`Xe`, lý do dùng `unique_ptr<Xe>`, chặn checkout lặp |
| **SV 3** | `BaiDoXe` (`.h`/`.cpp`) | YC1 (không trùng biển đang gửi, chỗ trống $\ge 0$), YC2 (CRUD & slot) | Sắp xếp danh sách xe/vé theo mã vé, loại xe, thời gian vào | Không `switch` tính tiền, không dồn `cin`/`cout` menu vào nghiệp vụ | Invariant chỗ trống, xử lý xe quay lại gửi sau khi ra, case hết chỗ |
| **SV 4** | `BaoCaoThongKe`, `LichSuGiaoDich` (`.h`/`.cpp`) | Đề bài 2.2 (tính phí & thống kê qua đa hình, không `switch` loại) | Thống kê doanh thu/số lượng theo loại & tra cứu lịch sử ra/vào | Không tự sửa `danhSachVe` hay `tongSlot` của `BaiDoXe` | Phân biệt doanh thu đã chốt vs tạm tính, xử lý danh sách rỗng |
| **SV 5** | `LuuTruFile`, `ConsoleMenu` (`main.cpp`) | YC2 (tách UI khỏi nghiệp vụ), D3 (tách `.h`/`.cpp`, 5–10 dữ liệu mẫu) | Đọc/ghi `.txt`/`.csv` & chạy kịch bản 8–10 test cases (D4) | Không viết logic tính tiền/chống trùng/phân loại trong `main.cpp` | Lý do tách `main.cpp`, xử lý file hỏng dòng/sai định dạng |

## 3. Sản phẩm bàn giao & checklist chốt trước khi nộp
- **D1**: Phiếu đăng ký đề tài, quy tắc YC1–YC3, 5 chức năng mở rộng & bảng phân công.
- **D2**: Class Diagram khớp 100% tên class, thuộc tính, phương thức, quan hệ với code.
- **D3**: Mã nguồn C++ tách `.h`/`.cpp`, biên dịch sạch, có 5–10 dữ liệu mẫu đủ 3 loại xe.
- **D4**: Bảng 8–10 test cases (hợp lệ, biên, sai, đa hình) + Nhật ký sử dụng AI.
- **D5**: Demo nhóm (5 phút) & vấn đáp cá nhân (3–4 phút/SV, không AI, không nhắc bài).
