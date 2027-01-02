# BTL Cấu trúc dữ liệu & Giải thuật — Mô phỏng điều phối tiến trình CPU

**Trường Đại học Thăng Long — Khoa Công nghệ Thông tin**  
**Học phần:** Cấu trúc dữ liệu và Giải thuật  
**Đề tài:** Đề tài 01 / Dữ liệu: `01_CPU` — Mô phỏng điều phối tiến trình CPU  
**Ngôn ngữ:** C++17

---

## 1. Thành viên nhóm

| Vai trò | MSSV | Họ và tên | GitHub | Nhánh / Phụ trách |
| :--- | :---: | :--- | :--- | :--- |
| **Nhóm trưởng** | `A54816` | **Phạm Duy Lợi** | `@duyloipham0-code` | `main` — `process.h`, `io_handler.*`, `scheduler.h`, khung `scheduler.cpp` (`finalizeResult`), `main.cpp`, `README.md` |
| Thành viên | `A55009` | **Nguyễn Thị Xuân Phương** | `@xuanphuong-07` | `feature/fcfs` — `scheduler.cpp` (hàm `runFCFS`) |
| Thành viên | `A54588` | **Đỗ Nguyễn Gia Vũ** | `@dogiavu` | `feature/rr` — `scheduler.cpp` (hàm `runRR`) |
| Thành viên | `A54909` | **Vũ Đình Tú** | `@Darkness2207` | `feature/improved` — `scheduler.cpp` (hàm `runRRImproved`), `BENCHMARK_TV4.md` |
| Thành viên | `A54453` | **Trần Văn Tuất** | `@ttuat2701` | `feature/test-report` — Bộ test tự tạo `custom_*.txt`, `RESULTS.md`, Báo cáo PDF |

---

## 2. Mô tả bài toán

Trong hệ thống một CPU, nhiều tiến trình cùng chờ được phục vụ. Mỗi tiến trình chỉ cần một đợt xử lý (không I/O, bỏ qua thời gian chuyển ngữ cảnh). Nếu chưa có tiến trình sẵn sàng, CPU phải chờ đến lần xuất hiện tiếp theo.

Chương trình mô phỏng và so sánh 3 thuật toán điều phối:
1. **FCFS (First-Come, First-Served):** Phục vụ theo thứ tự đến, chạy đến khi hoàn thành.
2. **Round Robin (RR) gốc:** Cấp CPU luân phiên từng lượng tử `q`, xử lý đúng thứ tự khi tiến trình mới đến trùng thời điểm kết thúc lượng tử.
3. **Round Robin (RR) cải tiến:** Trong hàng đợi sẵn sàng (`ready queue`), ưu tiên chọn tiến trình có `remainingTime` nhỏ nhất (tie-break theo `arrivalTime`, rồi thứ tự queue). Giúp giảm mạnh thời gian chờ trung bình với nhóm tiến trình ngắn/dài xen kẽ, nhưng có thể gây hiện tượng "đói CPU" (chờ lâu) cho tiến trình dài.

---

## 3. Cấu trúc thư mục

```text
duyloipham0-code-BTL-CTDL-CPU/
│
├── 📄 README.md                 # Hướng dẫn biên dịch, chạy chương trình & quy trình nhóm
├── 🚫 .gitignore                # Bỏ qua file biên dịch, backup cá nhân
│
├── ⚙️ [Khung chương trình — Phạm Duy Lợi (A54816)]
│   ├── process.h                # Định nghĩa struct Process, GanttItem, ScheduleResult
│   ├── io_handler.h             # Khai báo hàm đọc và kiểm tra dữ liệu đầu vào
│   ├── io_handler.cpp           # Cài đặt đọc file, bỏ qua comment (#), xử lý BOM UTF-8 & bắt lỗi
│   ├── scheduler.h              # Khai báo giao diện runFCFS, runRR, runRRImproved
│   └── main.cpp                 # Menu chức năng (0–7), Gantt, thống kê, đo thời gian <chrono>
│
├── 🧠 [Thuật toán điều phối — scheduler.cpp]
│   ├── finalizeResult()         # Helper dùng chung (Phạm Duy Lợi A54816)
│   ├── runFCFS()                # Cài đặt FCFS (Nguyễn Thị Xuân Phương A55009)
│   ├── runRR()                  # Cài đặt Round Robin gốc (Đỗ Nguyễn Gia Vũ A54588)
│   └── runRRImproved()          # Cài đặt Round Robin cải tiến (Vũ Đình Tú A54909)
│
├── 📊 [Dữ liệu chuẩn giảng viên cung cấp]
│   ├── sample.txt               # Ca kiểm thử cơ bản (n=2, q=2)
│   ├── tie.txt                  # Ca kiểm thử trùng arrival & đến đúng lúc hết lượng tử
│   ├── idle.txt                 # Ca kiểm thử khoảng CPU rỗi (IDLE)
│   ├── single.txt               # Ca kiểm thử 1 tiến trình
│   ├── invalid.txt              # Ca kiểm thử dữ liệu lỗi (q = 0)
│   ├── cpu10.txt                # Bộ dữ liệu 10 tiến trình
│   ├── cpu100.txt               # Bộ dữ liệu 100 tiến trình
│   ├── cpu1000.txt              # Bộ dữ liệu 1000 tiến trình
│   └── expected.csv             # Kết quả chuẩn đối chiếu FCFS_W và RR_W
│
└── 🧪 [Kiểm thử tự xây dựng — Trần Văn Tuất (A54453)]
    ├── custom_short_long.txt    # 1 tiến trình dài + 5 tiến trình ngắn (cải tiến giảm Wait TB)
    ├── custom_starvation.txt    # 1 tiến trình rất dài + 10 tiến trình ngắn (minh họa đói CPU)
    ├── custom_error.txt         # Dữ liệu lỗi tự tạo (arrival âm, trùng mã P1, burst = 0)
    └── RESULTS.md               # Bảng đối chiếu kết quả thực tế vs kỳ vọng
```

---

## 4. Biên dịch và chạy chương trình

### Lệnh biên dịch
Mở Terminal / Git Bash / PowerShell tại thư mục gốc của dự án và chạy:
```bash
g++ -std=c++17 -O2 main.cpp io_handler.cpp scheduler.cpp -o scheduler_sim
```

### Lệnh chạy chương trình
* **Windows (PowerShell / CMD):**
```powershell
chcp 65001
.\scheduler_sim.exe
```
* **Linux / macOS / Git Bash:**
```bash
./scheduler_sim
```

### Menu chức năng
```text
================= MENU =================
1. Nhập đường dẫn file dữ liệu mới
2. Nhập / đổi lượng tử thời gian q
3. Chạy FCFS
4. Chạy Round Robin gốc
5. Chạy Round Robin cải tiến
6. So sánh 3 phiên bản + đo thời gian
7. So sánh hai lượng tử q1 vs q2 (Round Robin)
0. Thoát
----------------------------------------
```

### Ví dụ chạy nhanh
```text
Chọn: 1
Nhập đường dẫn file: sample.txt

Chọn: 6
Kết quả mong đợi: FCFS_W = 2.000, RR_W = 1.500, RR cải tiến chạy không lỗi, Burst OK? = OK.
```

---

## 5. Định dạng file dữ liệu

```text
n q
PID1 arrival1 burst1
PID2 arrival2 burst2
...
```
* **Điều kiện hợp lệ:** `n > 0`, `q > 0`, `arrival >= 0`, `burst > 0`.
* Dòng trống và dòng bắt đầu bằng `#` được tự động bỏ qua.
* Chương trình tự động phát hiện và từ chối các lỗi: thiếu header, `n <= 0`, `q <= 0`, trùng mã tiến trình, `arrival < 0`, `burst <= 0`, sai định dạng, dữ liệu thừa trên dòng, hoặc số dòng thực tế khác `n`.

---

## 6. Bảng đối chiếu kết quả chuẩn (`expected.csv`)

| Case | File | `q` | `FCFS_W` | `RR_W` |
| :--- | :--- | :---: | :---: | :---: |
| `sample` | `sample.txt` | 2 | `2.0` | `1.5` |
| `single` | `single.txt` | 1 | `0.0` | `0.0` |
| `tie` | `tie.txt` | 2 | `2.6666666666666665` | `3.3333333333333335` |
| `idle` | `idle.txt` | 2 | `0.0` | `0.0` |
| `cpu10` | `cpu10.txt` | 4 | `46.7` | `65.3` |
| `cpu100` | `cpu100.txt` | 4 | `368.28` | `494.24` |
| `cpu1000` | `cpu1000.txt` | 4 | `3657.579` | `4877.698` |

*(Lưu ý: File `invalid.txt` có `q = 0` phải bị chương trình từ chối và báo lỗi).*

---

## 7. Bộ kiểm thử tự xây dựng

| File | Mục đích kiểm thử |
| :--- | :--- |
| `custom_short_long.txt` | 1 tiến trình dài (`P_LONG 0 20`) + 5 tiến trình ngắn cùng đến `t = 0`, `q = 2` → chứng minh thuật toán cải tiến giảm `Wait TB`. |
| `custom_starvation.txt` | 1 tiến trình rất dài (`P_LONG 0 40`) + 10 tiến trình ngắn rải nhịp → minh họa hiện tượng đói CPU (`P_LONG` phải chờ lâu hơn). |
| `custom_error.txt` | Chứa dữ liệu `arrival` âm, trùng mã `P1`, `burst = 0` → kiểm tra cơ chế bắt lỗi đầu vào. |

*(Chi tiết kết quả thực tế xem tại `RESULTS.md`).*

---

## 8. Ghi chú đo thời gian thực thi

Bộ đếm `std::chrono::high_resolution_clock` được bật `t0` ngay trước và tắt `t1` ngay sau lời gọi hàm thuật toán (`runFCFS`, `runRR`, `runRRImproved`). Thời gian đọc file và in kết quả nằm ngoài khoảng đo để đảm bảo tính khách quan theo đúng yêu cầu đề bài.

---

## 9. Quy trình làm việc nhóm trên GitHub

* Mỗi thành viên nhận **Issue** được giao, phát triển trên nhánh riêng (`feature/...`), commit bằng tài khoản GitHub cá nhân.
* Tuyệt đối không push trực tiếp vào nhánh `main`.
* Tạo **Pull Request (PR)** vào `main`, liên kết Issue bằng từ khóa `Closes #<số_issue>` và có ít nhất 1 thành viên rà soát trước khi nhóm trưởng thực hiện **Merge**.
* Trường hợp 3 thành viên cùng sửa `scheduler.cpp` (mỗi người 1 hàm): nhánh sau khi tạo PR sẽ được rebase/resolve conflict trực tiếp trên GitHub để giữ đủ cả 3 hàm `runFCFS`, `runRR`, `runRRImproved`.

| Nhánh | Người phụ trách |
| :--- | :--- |
| `main` | Phạm Duy Lợi (`A54816`) — Nhóm trưởng |
| `feature/fcfs` | Nguyễn Thị Xuân Phương (`A55009`) |
| `feature/rr` | Đỗ Nguyễn Gia Vũ (`A54588`) |
| `feature/improved` | Vũ Đình Tú (`A54909`) |
| `feature/test-report` | Trần Văn Tuất (`A54453`) |
