# Báo cáo Kết quả Kiểm thử — TV5 (Trần Văn Tuất — `A54453` / `@ttuat2701`)

- **Nhánh phát triển:** `feature/test-report`
- **Học phần:** Cấu trúc dữ liệu & Giải thuật — Đề tài 01 (`01_CPU`): Mô phỏng điều phối tiến trình CPU
- **Môi trường kiểm thử:** `g++ 16.1.0` (MSYS2, Windows x64), lệnh biên dịch:
  ```bash
  g++ -std=c++17 -O2 -Wall -Wextra main.cpp io_handler.cpp scheduler.cpp -o scheduler_sim
  ```
- **Quy trình thực thi:** Chạy trực tiếp chương trình qua Menu `1` (đọc file dữ liệu) và Menu `6` (so sánh đồng thời 3 phiên bản `FCFS`, `Round Robin gốc`, `Round Robin cải tiến` kèm đo thời gian thực thi và kiểm tra `Burst OK?`) trên đầy đủ **9 ca hợp lệ** (7 ca gốc đối chiếu `expected.csv` + 2 ca tự xây dựng) và **2 ca dữ liệu lỗi** (`invalid.txt`, `tests/custom_error.txt`).

---

## 1. Bảng tổng hợp kết quả 9 ca kiểm thử

### 1.1. Đối chiếu trực tiếp với kỳ vọng (`expected.csv`)

| Case | File | `q` | Kỳ vọng (`FCFS_W` / `RR_W`) | Thực tế (`FCFS_W` / `RR_W` / `RR cải tiến_W`) | Kết luận |
| :--- | :--- | :---: | :--- | :--- | :--- |
| `sample` | `sample.txt` | 2 | `2.0` / `1.5` | `2.000` / `1.500` / `1.500` | Đạt — khớp 100% `expected.csv`, `Burst OK` |
| `single` | `single.txt` | 1 | `0.0` / `0.0` | `0.000` / `0.000` / `0.000` | Đạt — khớp 100% `expected.csv`, `Burst OK` |
| `tie` | `tie.txt` | 2 | `2.6666666666666665` / `3.3333333333333335` | `2.667` / `3.333` / `1.667` | Đạt — khớp 100% `expected.csv`, `Burst OK` |
| `idle` | `idle.txt` | 2 | `0.0` / `0.0` | `0.000` / `0.000` / `0.000` | Đạt — khớp 100% `expected.csv`, `Burst OK` |
| `cpu10` | `cpu10.txt` | 4 | `46.7` / `65.3` | `46.700` / `65.300` / `35.000` | Đạt — khớp 100% `expected.csv`, `Burst OK` |
| `cpu100` | `cpu100.txt` | 4 | `368.28` / `494.24` | `368.280` / `494.240` / `236.360` | Đạt — khớp 100% `expected.csv`, `Burst OK` |
| `cpu1000` | `cpu1000.txt` | 4 | `3657.579` / `4877.698` | `3657.579` / `4877.698` / `2287.939` | Đạt — khớp 100% `expected.csv`, `Burst OK` |
| `custom_short_long` | `tests/custom_short_long.txt` | 2 | `RR cải tiến_W < RR_W < FCFS_W` *(giảm Wait TB khi ngắn/dài xen kẽ)* | `20.000` / `6.667` / `5.000` | Đạt — `RR cải tiến` giảm 25.00% so với RR gốc, 75.00% so với FCFS, `Burst OK` |
| `custom_starvation` | `tests/custom_starvation.txt` | 2 | `RR cải tiến_W` giảm mạnh nhưng `P_LONG` bị trì hoãn cấp CPU *(đói CPU)* | `36.364` / `6.182` / `1.818` | Đạt — `Wait TB` giảm 70.59% so với RR gốc, `P_LONG` chờ chạy lần đầu tới `t = 20`, `Burst OK` |

### 1.2. Chi tiết đầy đủ các chỉ số đo được trên 9 ca (Menu 6)

| Case | `n` | `q` | Thuật toán | Wait TB | Resp TB | Turn TB | `contextSwitches` | Time (ms) | `Burst OK?` |
| :--- | :---: | :---: | :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| `sample` | 2 | 2 | FCFS | 2.000 | 2.000 | 5.500 | 2 | 0.026 | OK |
| `sample` | 2 | 2 | RR gốc | 1.500 | 0.500 | 5.000 | 3 | 0.024 | OK |
| `sample` | 2 | 2 | RR cải tiến | 1.500 | 0.500 | 5.000 | 3 | 0.006 | OK |
| `single` | 1 | 1 | FCFS | 0.000 | 0.000 | 3.000 | 1 | 0.024 | OK |
| `single` | 1 | 1 | RR gốc | 0.000 | 0.000 | 3.000 | 1 | 0.015 | OK |
| `single` | 1 | 1 | RR cải tiến | 0.000 | 0.000 | 3.000 | 1 | 0.006 | OK |
| `tie` | 3 | 2 | FCFS | 2.667 | 2.667 | 5.667 | 3 | 0.011 | OK |
| `tie` | 3 | 2 | RR gốc | 3.333 | 1.333 | 6.333 | 5 | 0.010 | OK |
| `tie` | 3 | 2 | RR cải tiến | 1.667 | 1.667 | 4.667 | 3 | 0.004 | OK |
| `idle` | 2 | 2 | FCFS | 0.000 | 0.000 | 1.500 | 2 | 0.014 | OK |
| `idle` | 2 | 2 | RR gốc | 0.000 | 0.000 | 1.500 | 2 | 0.009 | OK |
| `idle` | 2 | 2 | RR cải tiến | 0.000 | 0.000 | 1.500 | 2 | 0.004 | OK |
| `cpu10` | 10 | 4 | FCFS | 46.700 | 46.700 | 60.700 | 10 | 0.018 | OK |
| `cpu10` | 10 | 4 | RR gốc | 65.300 | 13.100 | 79.300 | 35 | 0.025 | OK |
| `cpu10` | 10 | 4 | RR cải tiến | 35.000 | 34.200 | 49.000 | 11 | 0.011 | OK |
| `cpu100` | 100 | 4 | FCFS | 368.280 | 368.280 | 379.180 | 100 | 0.098 | OK |
| `cpu100` | 100 | 4 | RR gốc | 494.240 | 134.200 | 505.140 | 309 | 0.271 | OK |
| `cpu100` | 100 | 4 | RR cải tiến | 236.360 | 235.910 | 247.260 | 111 | 0.128 | OK |
| `cpu1000` | 1000 | 4 | FCFS | 3657.579 | 3657.579 | 3667.999 | 1000 | 11.034 | OK |
| `cpu1000` | 1000 | 4 | RR gốc | 4877.698 | 1412.142 | 4888.118 | 2985 | 37.200 | OK |
| `cpu1000` | 1000 | 4 | RR cải tiến | 2287.939 | 2287.716 | 2298.359 | 1061 | 15.639 | OK |
| `custom_short_long` | 6 | 2 | FCFS | 20.000 | 20.000 | 25.000 | 6 | 0.013 | OK |
| `custom_short_long` | 6 | 2 | RR gốc | 6.667 | 5.000 | 11.667 | 7 | 0.011 | OK |
| `custom_short_long` | 6 | 2 | RR cải tiến | 5.000 | 5.000 | 10.000 | 6 | 0.006 | OK |
| `custom_starvation` | 11 | 2 | FCFS | 36.364 | 36.364 | 41.818 | 11 | 0.015 | OK |
| `custom_starvation` | 11 | 2 | RR gốc | 6.182 | 4.364 | 11.636 | 15 | 0.013 | OK |
| `custom_starvation` | 11 | 2 | RR cải tiến | 1.818 | 1.818 | 7.273 | 11 | 0.008 | OK |

### 1.3. Kiểm thử bổ sung xử lý dữ liệu đầu vào không hợp lệ

| File | Lỗi cài sẵn trong file | Hành vi thực tế của chương trình | Kết luận |
| :--- | :--- | :--- | :---: |
| `invalid.txt` | `q = 0` ở dòng header | Từ chối file, in `[LỖI] Lượng tử thời gian q phải > 0 — nhận được q = 0` | Đạt |
| `tests/custom_error.txt` | Dòng 3: `arrival = -1`; Dòng 4: trùng mã `P1`; Dòng 5: `burst = 0` | Từ chối file, báo đủ cả 3 lỗi chính xác theo từng dòng (`Dòng 3`, `Dòng 4`, `Dòng 5`) | Đạt |

---

## 2. Bảng chênh lệch FCFS → Round Robin gốc (các ca tiêu biểu)

| Case (`q`) | `FCFS_W` | `RR_W` | Chênh Wait TB (`RR - FCFS`) | Tỷ lệ đổi Wait TB | `Resp TB` (FCFS → RR) | `contextSwitches` (FCFS → RR) | Tiến trình hưởng lợi nhiều nhất ở RR | Tiến trình chờ lâu hơn nhiều nhất ở RR |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :--- | :--- |
| `sample` (`q = 2`) | 2.000 | 1.500 | `-0.500` | `-25.00%` | `2.000 → 0.500` | `2 → 3` | `P2` (Wait `4 → 1`, giảm `3`) | `P1` (Wait `0 → 2`, tăng `2`) |
| `tie` (`q = 2`) | 2.667 | 3.333 | `+0.667` | `+25.00%` | `2.667 → 1.333` | `3 → 5` | `P2` (Wait `4 → 2`, giảm `2`) | `P1` (Wait `0 → 4`, tăng `4`) |
| `cpu10` (`q = 4`) | 46.700 | 65.300 | `+18.600` | `+39.83%` | `46.700 → 13.100` | `10 → 35` | `P3` (Wait `72 → 18`, giảm `54`) | `P7` (Wait `1 → 89`, tăng `88`) |
| `cpu100` (`q = 4`) | 368.280 | 494.240 | `+125.960` | `+34.20%` | `368.280 → 134.200` | `100 → 309` | `P29` (giảm `443` đơn vị chờ) | `P63` (tăng `646` đơn vị chờ) |
| `cpu1000` (`q = 4`) | 3657.579 | 4877.698 | `+1220.119` | `+33.36%` | `3657.579 → 1412.142` | `1000 → 2985` | `P598` (giảm `4518` đơn vị chờ) | `P954` (tăng `6735` đơn vị chờ) |
| `custom_short_long` (`q = 2`) | 20.000 | 6.667 | `-13.333` | `-66.67%` | `20.000 → 5.000` | `6 → 7` | `P1..P5` (mỗi tiến trình giảm `18`) | `P_LONG` (Wait `0 → 10`, tăng `10`) |
| `custom_starvation` (`q = 2`) | 36.364 | 6.182 | `-30.182` | `-83.00%` | `36.364 → 4.364` | `11 → 15` | `P1, P2` (Wait `40 → 2`, giảm `38`) | `P_LONG` (Wait `0 → 20`, tăng `20`) |

**Nhận xét chính (FCFS → RR gốc):**
- **Cải thiện vượt trội thời gian phản hồi (`Resp TB`):** Ở mọi ca có nhiều tiến trình đến gần nhau, RR gốc giảm mạnh `Resp TB` so với FCFS (ví dụ `cpu10`: `46.700 → 13.100`, `cpu1000`: `3657.579 → 1412.142`) vì không để một tiến trình dài độc chiếm CPU ngay từ đầu (phá vỡ *hiệu ứng đoàn tàu — Convoy Effect* như thấy rõ ở `custom_short_long` và `custom_starvation`).
- **Đánh đổi trên tập phân bố burst đồng đều/ngẫu nhiên:** Trên `tie`, `cpu10`, `cpu100`, `cpu1000`, `Wait TB` của RR gốc cao hơn FCFS khoảng **25%–40%** và số lần đổi tiến trình (`contextSwitches`) tăng khoảng **3 lần** do nhiều tiến trình dài phải xoay vòng nhiều lượt mới hoàn tất.

---

## 3. So sánh Round Robin gốc → Round Robin cải tiến trên `custom_short_long.txt` và `custom_starvation.txt`

### 3.1. Bảng so sánh chi tiết (kèm FCFS làm mốc đối chiếu)

| Bộ dữ liệu (`q = 2`) | Thuật toán | Wait TB | Resp TB | Turn TB | `contextSwitches` | Time (ms) | `Burst OK?` | `P_LONG.waitingTime` | `P_LONG.firstRunTime` (`Resp`) | `P_LONG.finishTime` |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `tests/custom_short_long.txt` *(1 dài `20` + 5 ngắn `2`, cùng `t = 0`)* | FCFS *(mốc)* | 20.000 | 20.000 | 25.000 | 6 | 0.013 | OK | **0** | 0 | 20 |
| `tests/custom_short_long.txt` | **RR gốc** | **6.667** | 5.000 | 11.667 | 7 | 0.011 | OK | **10** *(+10 vs FCFS)* | **0** | 30 |
| `tests/custom_short_long.txt` | **RR cải tiến** | **5.000** | 5.000 | 10.000 | 6 | 0.006 | OK | **10** *(+10 vs FCFS; +0 vs RR gốc)* | **10** *(+10 vs RR gốc)* | 30 |
| `tests/custom_starvation.txt` *(1 dài `40` + 10 ngắn `2` đến cách đều 2 đv)* | FCFS *(mốc)* | 36.364 | 36.364 | 41.818 | 11 | 0.015 | OK | **0** | 0 | 40 |
| `tests/custom_starvation.txt` | **RR gốc** | **6.182** | 4.364 | 11.636 | 15 | 0.013 | OK | **20** *(+20 vs FCFS)* | **0** | 60 |
| `tests/custom_starvation.txt` | **RR cải tiến** | **1.818** | 1.818 | 7.273 | 11 | 0.008 | OK | **20** *(+20 vs FCFS; +0 vs RR gốc)* | **20** *(+20 vs RR gốc)* | 60 |

### 3.2. Phân tích hiệu quả tối ưu & hiện tượng đói CPU (Starvation)

1. **Tối ưu thời gian chờ trung bình (`custom_short_long.txt`):**
   - Trong **RR gốc**, do `P_LONG` đứng đầu hàng đợi tại `t = 0`, nó chạy lát cắt đầu `[0-2]` trước khi nhường cho `P1..P5`, khiến mỗi tiến trình ngắn phải chờ thêm đúng `2` đơn vị thời gian (`Wait TB = 6.667`, `7` lượt đổi tiến trình).
   - Trong **RR cải tiến**, tại `t = 0` thuật toán ưu tiên chọn tiến trình có `remainingTime` nhỏ nhất nên toàn bộ `P1..P5` chạy xong liên tiếp trong `[0-10]`, sau đó `P_LONG` chạy trọn vẹn `[10-30]`. Kết quả: `Wait TB` giảm từ **6.667 → 5.000** (**-25.00%** so với RR gốc, **-75.00%** so với FCFS) và `contextSwitches` giảm từ `7 → 6`.

2. **Minh họa hiện tượng đói CPU (`custom_starvation.txt`):**
   - **Chênh lệch trên `P_LONG.waitingTime`:**
     - So với **FCFS**, `P_LONG.waitingTime` tăng từ **0 → 20** (**+20 đơn vị chờ**) ở cả RR gốc và RR cải tiến (ở `custom_short_long.txt` tăng từ **0 → 10**, tức **+10 đơn vị chờ**).
     - So giữa **RR gốc** và **RR cải tiến** trên bộ hữu hạn 10 tiến trình ngắn này, `P_LONG.waitingTime` cùng bằng **20** (chênh **0**), bởi vì toàn bộ 10 tiến trình ngắn có tổng burst đúng bằng `20` và đều hoàn thành trước khi `P_LONG` xong (tổng thời gian CPU toàn hệ thống cố định là `40 + 20 = 60`, nên cả hai thuật toán đều cho `P_LONG.finishTime = 60`).
   - **Bản chất đói CPU thể hiện trực tiếp qua `P_LONG.firstRunTime` / `P_LONG.responseTime` và biểu đồ Gantt:**
     - Ở **RR gốc**: `| P_LONG [0-2] | P1 [2-4] | P2 [4-6] | P_LONG [6-8] | P3..P5 | P_LONG [14-16] | P6..P9 | P_LONG [24-26] | P10 [26-28] | P_LONG [28-60] |`. Dù có nhiều tiến trình ngắn đến liên tục, `P_LONG` vẫn **được phục vụ ngay tại `t = 0`** (`firstRunTime = 0`, `responseTime = 0`) và được xen lượt đều đặn ở các mốc `t = 0, 6, 14, 24`.
     - Ở **RR cải tiến**: `| P1 [0-2] | P2 [2-4] | ... | P10 [18-20] | P_LONG [20-60] |`. Mỗi khi đến mốc `t = 0, 2, 4, ..., 18`, tiến trình ngắn mới đến luôn có `remainingTime = 2 < 40`, đẩy `P_LONG` ra sau hoàn toàn. Do đó, `P_LONG.firstRunTime` (và `P_LONG.responseTime`) tăng vọt từ **0 → 20** (**+20 đơn vị**), tức `P_LONG` **không nhận được bất kỳ lát cắt CPU nào** chừng nào còn dòng tiến trình ngắn đi vào hệ thống. Nếu luồng tiến trình ngắn tiếp tục đến đều đặn sau `t = 18`, `P_LONG` sẽ rơi vào trạng thái **đói CPU vô hạn** (`waitingTime → ∞`, `responseTime → ∞`).
   - **Hệ quả trên các tập dữ liệu lớn thực tế:** Khi các tiến trình có `burstTime` đa dạng và đến rải rác, hiện tượng đẩy lùi tiến trình dài còn làm `waitingTime` của riêng các tiến trình dài tăng mạnh ngay cả so với **RR gốc**:
     - `tie.txt`: `P1` có `waitingTime` tăng từ `4 → 5` (**+1**), `responseTime` tăng `0 → 5`.
     - `cpu100.txt`: `P83` có `waitingTime` tăng **+424** đơn vị so với RR gốc (dù `Wait TB` toàn cục giảm **52.18%**: `494.240 → 236.360`).
     - `cpu1000.txt`: `P798` có `waitingTime` tăng **+7326** đơn vị so với RR gốc (dù `Wait TB` toàn cục giảm **53.09%**: `4877.698 → 2287.939`).

---

## 4. Ghi chú về phương pháp đo thời gian thực thi

- Trong `main.cpp` (Menu `3`, `4`, `5`, `6`, `7`), thời gian thực thi của mỗi thuật toán được đo bằng `std::chrono::high_resolution_clock`:
  ```cpp
  auto t0 = std::chrono::high_resolution_clock::now();
  res[i] = runAlgorithm(...); // runFCFS / runRR / runRRImproved
  auto t1 = std::chrono::high_resolution_clock::now();
  times[i] = std::chrono::duration<double, std::milli>(t1 - t0).count();
  ```
- Khoảng đo `t1 - t0` **CHỈ bao quanh duy nhất lời gọi hàm thuật toán** (`runFCFS`, `runRR`, `runRRImproved`); **không** bao gồm thời gian đọc/kiểm tra file dữ liệu (`readProcessesFromFile`) và **không** bao gồm thời gian in biểu đồ Gantt, bảng tiến trình hay bảng tổng hợp ra màn hình.
- Với các bộ test nhỏ (`n <= 11`), thời gian thực thi chỉ ở mức vài micro-giây (`0.004 – 0.026 ms`) nên dễ chịu dao động nhẹ của bộ lập lịch hệ điều hành và cache CPU. Xu hướng hiệu năng thể hiện rõ ràng nhất trên bộ lớn `cpu1000.txt` (`n = 1000, q = 4`):
  - **FCFS:** `11.034 ms` (nhanh nhất, `1000` khoảng Gantt, không phải xoay vòng).
  - **RR cải tiến:** `15.639 ms` (`1061` khoảng Gantt — dù phải quét `ready` queue chọn `remainingTime` nhỏ nhất, số lần đổi ngữ cảnh ít hơn gần 3 lần so với RR gốc nên chạy nhanh hơn RR gốc đáng kể).
  - **RR gốc:** `37.200 ms` (`2985` khoảng Gantt — chi phí cao hơn do số vòng lặp lát cắt và kiểm tra `burstVerified` trên vector Gantt dài hơn).
