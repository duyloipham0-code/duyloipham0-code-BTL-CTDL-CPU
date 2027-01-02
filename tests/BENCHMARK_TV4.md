# Báo cáo Benchmark — TV4 (Vũ Đình Tú — `Darkness2207`)

- **Nhánh:** `feature/improved`
- **Hàm cài đặt:** `runRRImproved` trong `scheduler.cpp`
- **Nguyên tắc chọn tiến trình từ `ready` queue:**
  1. Quét toàn bộ `ready`, chọn tiến trình có `remainingTime` nhỏ nhất.
  2. Nếu `remainingTime` bằng nhau: ưu tiên tiến trình có `arrivalTime` nhỏ hơn.
  3. Nếu vẫn bằng nhau: lấy tiến trình xuất hiện trước trong `ready` queue.
- **Lệnh biên dịch:**
  ```bash
  g++ -std=c++17 -O2 -Wall -Wextra main.cpp io_handler.cpp scheduler.cpp -o scheduler_sim
  ```

> **Lưu ý về trạng thái nhánh `main`:**
> - Cấu trúc thư mục hiện tại trên `main` đặt trực tiếp các file nguồn (`scheduler.cpp`, `main.cpp`, `io_handler.cpp`, ...) và các file dữ liệu (`sample.txt`, `cpu10.txt`, `cpu100.txt`, `cpu1000.txt`, `expected.csv`, ...) tại thư mục gốc của repository.
> - Tại thời điểm tạo PR này, Issue #2 (`runFCFS`) và Issue #3 (`runRR`) chưa được merge vào `main`, nên trong `scheduler.cpp` hai hàm `runFCFS` và `runRR` vẫn là khung mặc định (`return ScheduleResult{};`).
> - Để giữ nguyên `runFCFS` và `runRR` trong `scheduler.cpp` (tránh xung đột merge), số liệu của `FCFS` và `RR gốc` trong bảng dưới đây được đo bằng bản cài đặt tham chiếu kiểm chứng khớp 100% với `expected.csv`, còn `RR cải tiến` được đo trực tiếp từ `runRRImproved` trong `scheduler.cpp` (trình biên dịch `g++ 16.2.0 -std=c++17 -O2`).

---

## 1. Kết quả kiểm thử nhanh trên bộ test nhỏ (`sample.txt`, `single.txt`, `tie.txt`, `idle.txt`)

| File | `q` | Thuật toán | Wait TB | Resp TB | Turn TB | Đổi CT | Time (ms) | Burst OK? |
| :--- | :---: | :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| `sample.txt` | 2 | FCFS | 2.000 | 2.000 | 5.500 | 2 | 0.012 | OK |
| `sample.txt` | 2 | RR gốc | 1.500 | 0.500 | 5.000 | 3 | 0.009 | OK |
| `sample.txt` | 2 | RR cải tiến | 1.500 | 0.500 | 5.000 | 3 | 0.009 | OK |
| `single.txt` | 1 | FCFS | 0.000 | 0.000 | 3.000 | 1 | 0.003 | OK |
| `single.txt` | 1 | RR gốc | 0.000 | 0.000 | 3.000 | 1 | 0.004 | OK |
| `single.txt` | 1 | RR cải tiến | 0.000 | 0.000 | 3.000 | 1 | 0.003 | OK |
| `tie.txt` | 2 | FCFS | 2.667 | 2.667 | 5.667 | 3 | 0.005 | OK |
| `tie.txt` | 2 | RR gốc | 3.333 | 1.333 | 6.333 | 5 | 0.005 | OK |
| `tie.txt` | 2 | RR cải tiến | 1.667 | 1.667 | 4.667 | 3 | 0.004 | OK |
| `idle.txt` | 2 | FCFS | 0.000 | 0.000 | 1.500 | 2 | 0.004 | OK |
| `idle.txt` | 2 | RR gốc | 0.000 | 0.000 | 1.500 | 2 | 0.003 | OK |
| `idle.txt` | 2 | RR cải tiến | 0.000 | 0.000 | 1.500 | 2 | 0.004 | OK |

*(Đối chiếu `expected.csv`: `FCFS_W` và `RR_W` trên `sample`, `single`, `tie`, `idle` khớp hoàn toàn).*

---

## 2. Benchmark bắt buộc trên 3 bộ dữ liệu lớn (`q = 4`)

### 2.1. `cpu10.txt` (10 tiến trình, `q = 4`)

| Thuật toán | Wait TB | Resp TB | Turn TB | Đổi CT | Time (ms) | Burst OK? |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| FCFS | 46.700 | 46.700 | 60.700 | 10 | 0.009 | OK |
| RR gốc | 65.300 | 13.100 | 79.300 | 35 | 0.051 | OK |
| RR cải tiến | 35.000 | 34.200 | 49.000 | 11 | 0.013 | OK |

### 2.2. `cpu100.txt` (100 tiến trình, `q = 4`)

| Thuật toán | Wait TB | Resp TB | Turn TB | Đổi CT | Time (ms) | Burst OK? |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| FCFS | 368.280 | 368.280 | 379.180 | 100 | 0.083 | OK |
| RR gốc | 494.240 | 134.200 | 505.140 | 309 | 0.462 | OK |
| RR cải tiến | 236.360 | 235.910 | 247.260 | 111 | 0.112 | OK |

### 2.3. `cpu1000.txt` (1000 tiến trình, `q = 4`)

| Thuật toán | Wait TB | Resp TB | Turn TB | Đổi CT | Time (ms) | Burst OK? |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| FCFS | 3657.579 | 3657.579 | 3667.999 | 1000 | 5.040 | OK |
| RR gốc | 4877.698 | 1412.142 | 4888.118 | 2985 | 21.714 | OK |
| RR cải tiến | 2287.939 | 2287.716 | 2298.359 | 1061 | 8.309 | OK |

*(Khi chạy trực tiếp menu 6 trên `scheduler_sim` với `scheduler.cpp` hiện tại, `RR cải tiến` cho kết quả `Wait TB / Resp TB / Turn TB / Đổi CT / Burst OK?` giống hệt các hàng `RR cải tiến` ở trên: `35.000 / 34.200 / 49.000 / 11 / OK`, `236.360 / 235.910 / 247.260 / 111 / OK`, `2287.939 / 2287.716 / 2298.359 / 1061 / OK`).*

---

## 3. Nhận xét & Kiểm thử `custom_starvation.txt`

- **Hiệu quả giảm thời gian chờ và số lần đổi ngữ cảnh:**
  - So với **RR gốc**, **RR cải tiến** giảm mạnh `Wait TB` trên cả 3 tập dữ liệu: giảm **46.40%** ở `cpu10.txt` (65.300 → 35.000), **52.18%** ở `cpu100.txt` (494.240 → 236.360) và **53.09%** ở `cpu1000.txt` (4877.698 → 2287.939).
  - So với **FCFS**, **RR cải tiến** cũng giảm `Wait TB` lần lượt **25.05%**, **35.82%** và **37.45%**.
  - Số lần chuyển ngữ cảnh (`Đổi CT`) của **RR cải tiến** giảm gần 3 lần so với **RR gốc** (35 → 11, 309 → 111, 2985 → 1061) do các tiến trình ngắn nhanh chóng hoàn thành liên tiếp mà không phải xoay vòng nhiều lượt.
- **Đánh đổi (Trade-off):**
  - `Resp TB` của **RR cải tiến** lớn hơn **RR gốc** (nhưng vẫn nhỏ hơn **FCFS**) vì tiến trình có `remainingTime` lớn phải nhường CPU cho các tiến trình ngắn đến sau.
- **Trạng thái `custom_starvation.txt` (TV5):**
  - Tại thời điểm thực hiện benchmark, nhánh của TV5 (Issue #5) chưa merge vào `main` nên chưa có file `custom_starvation.txt` trong repository để chạy bổ sung. Khi TV5 bổ sung file này, có thể chạy trực tiếp bằng Menu 6 để quan sát chỉ số `waitingTime` của `P_LONG` tăng lên so với RR gốc (minh họa hiện tượng đói CPU).
