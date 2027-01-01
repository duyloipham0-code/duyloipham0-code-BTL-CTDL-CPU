# BTL Cấu trúc dữ liệu & Giải thuật — Mô phỏng điều phối tiến trình CPU

**Trường Đại học Thăng Long — Khoa Công nghệ Thông tin**  
**Học phần:** Cấu trúc dữ liệu và Giải thuật  
**Đề tài:** Đề tài 01 / Dữ liệu: `01_CPU` — Mô phỏng điều phối tiến trình CPU  
**Ngôn ngữ:** C++17

---

## 1. Thành viên nhóm

| Vai trò | MSSV | Họ và tên | GitHub | Nhánh / Phụ trách |
| :--- | :---: | :--- | :--- | :--- |
| **Nhóm trưởng** | `A54816` | **Phạm Duy Lợi** | `@duyloipham0-code` | `main` — `process.h`, `io_handler.*`, `scheduler.h`, `main.cpp`, `README.md` |
| Thành viên | `A55009` | **Nguyễn Thị Xuân Phương** | `@xuanphuong-07` | `feature/fcfs` — `fcfs.cpp` |
| Thành viên | `A54588` | **Đỗ Nguyễn Gia Vũ** | `@dogiavu` | `feature/rr` — `round_robin.cpp` |
| Thành viên | `A54909` | **Vũ Đình Tú** | `@Darkness2207` | `feature/improved` — `improved.cpp`, `BENCHMARK_TV4.md` |
| Thành viên | `A54453` | **Trần Văn Tuất** | `@ttuat2701` | `feature/test-report` — Bộ test tự tạo, `RESULTS.md`, Báo cáo PDF & Slide |

---

## 2. Mô tả bài toán

Trong hệ thống một CPU, nhiều tiến trình cùng chờ được phục vụ. Mỗi tiến trình chỉ cần một đợt xử lý (không I/O, bỏ qua thời gian chuyển ngữ cảnh). Nếu chưa có tiến trình sẵn sàng, CPU phải chờ đến lần xuất hiện tiếp theo.

Chương trình mô phỏng và so sánh 3 thuật toán điều phối:
1. **FCFS (First-Come, First-Served):** Phục vụ theo thứ tự đến, chạy đến khi hoàn thành.
2. **Round Robin (RR) gốc:** Cấp CPU luân phiên từng lượng tử `q`, xử lý đúng thứ tự khi tiến trình mới đến trùng thời điểm kết thúc lượng tử.
3. **Round Robin (RR) cải tiến:** Trong hàng đợi sẵn sàng (`ready queue`), ưu tiên chọn tiến trình có `remainingTime` nhỏ nhất (tie-break theo `arrivalTime`, rồi thứ tự queue). Giúp giảm mạnh thời gian chờ trung bình với nhóm tiến trình ngắn/dài xen kẽ, nhưng có thể gây hiện tượng "đói CPU" (chờ lâu) cho tiến trình dài.

---

## 3. Cấu trúc thư mục

Toàn bộ mã nguồn và dữ liệu kiểm thử được tổ chức gọn gàng tại thư mục gốc để thuận tiện cho việc biên dịch và chạy thực nghiệm:

| Nhóm | Tên file | Chức năng / Người phụ trách |
| :--- | :--- | :--- |
| **Khung chương trình** | `process.h` | Khai báo `struct Process`, `GanttItem`, `ScheduleResult` *(Phạm Duy Lợi)* |
| | `scheduler.h` | Khai báo giao diện 3 hàm thuật toán điều phối *(Phạm Duy Lợi)* |
| | `io_handler.h` / `.cpp` | Đọc dữ liệu đầu vào, bỏ qua comment `#` và kiểm tra lỗi *(Phạm Duy Lợi)* |
| | `main.cpp` | Menu chức năng (0–7), vẽ biểu đồ Gantt, thống kê & đo thời gian *(Phạm Duy Lợi)* |
| **Thuật toán điều phối** | `fcfs.cpp` | Thuật toán FCFS *(Nguyễn Thị Xuân Phương — A55009)* |
| | `round_robin.cpp` | Thuật toán Round Robin gốc *(Đỗ Nguyễn Gia Vũ — A54588)* |
| | `improved.cpp` | Thuật toán Round Robin cải tiến *(Vũ Đình Tú — A54909)* |
| **Dữ liệu chuẩn** | `sample.txt`, `tie.txt`, `idle.txt`, `single.txt`, `invalid.txt` | Bộ dữ liệu kiểm thử cơ bản và ca biên do giảng viên cung cấp |
| | `cpu10.txt`, `cpu100.txt`, `cpu1000.txt` | Bộ dữ liệu lớn dùng để đo hiệu năng và thời gian chạy |
| | `expected.csv` | Bảng kết quả chuẩn đối chiếu thời gian chờ trung bình (`FCFS_W`, `RR_W`) |
| **Kiểm thử & Tài liệu** | `custom_*.txt` | Các ca kiểm thử tự xây dựng *(Trần Văn Tuất — A54453)* |
| | `README.md` | Hướng dẫn biên dịch, chạy chương trình và quy trình làm việc nhóm |

---

## 4. Biên dịch và chạy chương trình

### Lệnh biên dịch
Mở Terminal tại thư mục gốc của dự án và chạy:
```bash
g++ -std=c++17 -O2 main.cpp io_handler.cpp fcfs.cpp round_robin.cpp improved.cpp -o scheduler_sim
```

### Lệnh chạy chương trình
* **Trên Windows (PowerShell / CMD):**
```powershell
chcp 65001
.\scheduler_sim.exe
```
* **Trên Linux / macOS:**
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
Kết quả mong đợi: FCFS_W = 2.000, RR_W = 1.500, Burst OK? = OK.
```

---

## 5. Định dạng file dữ liệu

```text
n q
PID1 arrival1 burst1
PID2 arrival2 burst2
...
```
* Điều kiện hợp lệ: `n > 0`, `q > 0`, `arrival >= 0`, `burst > 0`.
* Dòng trống và dòng bắt đầu bằng `#` được tự động bỏ qua.
* Chương trình tự động phát hiện và từ chối các lỗi: thiếu header, `n <= 0`, `q <= 0`, trùng mã tiến trình, `arrival < 0`, `burst <= 0`, sai định dạng, hoặc số dòng thực tế khác `n`.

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
| `custom_short_long.txt` | 1 tiến trình dài + 5 tiến trình ngắn cùng đến `t = 0`, `q = 2` → chứng minh thuật toán cải tiến giảm mạnh `Wait TB`. |
| `custom_starvation.txt` | 1 tiến trình rất dài + 10 tiến trình ngắn rải nhịp → minh họa hiện tượng đói CPU (`P_LONG` phải chờ lâu hơn). |
| `custom_error.txt` | Chứa dữ liệu `arrival` âm, trùng mã `P1`, `burst = 0` → kiểm tra cơ chế bắt lỗi đầu vào. |

---

## 8. Ghi chú đo thời gian thực thi

Bộ đếm `std::chrono::high_resolution_clock` được bật `t0` ngay trước và tắt `t1` ngay sau lời gọi hàm thuật toán (`runFCFS`, `runRR`, `runRRImproved`). Thời gian đọc file và in kết quả nằm ngoài khoảng đo để đảm bảo tính khách quan theo đúng yêu cầu đề bài.

---

## 9. Quy trình làm việc nhóm trên GitHub

* Mỗi thành viên nhận **Issue** được giao, phát triển trên nhánh riêng (`feature/...`), commit bằng tài khoản GitHub cá nhân.
* Tuyệt đối không push trực tiếp vào nhánh `main`.
* Tạo **Pull Request (PR)** vào `main`, liên kết Issue bằng từ khóa `Closes #<số_issue>` và có ít nhất 1 thành viên rà soát trước khi nhóm trưởng thực hiện **Merge**.

| Nhánh | Người phụ trách |
| :--- | :--- |
| `main` | Phạm Duy Lợi (`A54816`) — Nhóm trưởng |
| `feature/fcfs` | Nguyễn Thị Xuân Phương (`A55009`) |
| `feature/rr` | Đỗ Nguyễn Gia Vũ (`A54588`) |
| `feature/improved` | Vũ Đình Tú (`A54909`) |
| `feature/test-report` | Trần Văn Tuất (`A54453`) |
