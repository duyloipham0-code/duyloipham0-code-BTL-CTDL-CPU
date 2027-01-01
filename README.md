
# BTL Cấu trúc dữ liệu và Giải thuật - Đề tài 01: Mô phỏng điều phối tiến trình CPU

## 1. Phân công thành viên (Nhóm 5 người)

| STT | Họ và tên | Mã SV | Nhiệm vụ chính | Nhánh Git |
| :--- | :--- | :--- | :--- | :--- |
| 1 | [Tên Nhóm trưởng] | [MSV] | Thiết kế cấu trúc dữ liệu, xử lý đọc/bắt lỗi đầu vào (`io_handler`), quản lý GitHub & tích hợp | `main` |
| 2 | [Tên Thành viên 2] | [MSV] | Cài đặt thuật toán FCFS (`scheduler.cpp`), viết Chương 2 & Chương 3 (FCFS) | `feature/fcfs` |
| 3 | [Tên Thành viên 3] | [MSV] | Cài đặt thuật toán Round Robin & đánh giá đa lượng tử (`scheduler.cpp`), làm Slide | `feature/rr` |
| 4 | [Tên Thành viên 4] | [MSV] | Đề xuất & cài đặt thuật toán cải tiến (`scheduler.cpp`), phân tích hiệu năng | `feature/improved` |
| 5 | [Tên Thành viên 5] | [MSV] | Xây dựng giao diện hiển thị Gantt, bộ Test cases tự tạo & tổng hợp Báo cáo PDF | `feature/test-report` |

## 2. Yêu cầu môi trường & Lệnh biên dịch
- Trình biên dịch hỗ trợ chuẩn **C++17** trở lên (`g++`).
- Mở Terminal tại thư mục gốc của dự án và chạy lệnh:
```bash
g++ -std=c++17 -O2 src/main.cpp src/io_handler.cpp src/scheduler.cpp -o scheduler_sim
```

## 3. Cách chạy chương trình
- **Trên Windows (PowerShell/CMD):**
```powershell
chcp 65001
.\scheduler_sim.exe
```
- **Trên Linux / macOS:**
```bash
./scheduler_sim
```

## 4. Ví dụ minh họa (với file `tests/sample`)
- **Đầu vào (`tests/sample`):**
```text
2 2
P1 0 5
P2 1 2
```
- **Kết quả chạy chương trình:**
  - **FCFS:** Biểu đồ Gantt `| P1 [0-5] | P2 [5-7] |` — Thời gian chờ trung bình: `2.000`
  - **Round Robin (q = 2):** Biểu đồ Gantt `| P1 [0-2] | P2 [2-4] | P1 [4-6] | P1 [6-7] |` — Thời gian chờ trung bình: `1.500`
