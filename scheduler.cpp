#include "scheduler.h"

#include <algorithm>
#include <deque>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

#include <algorithm>
#include <numeric>
// ===========================================================================
// KHUNG SƯỜN (TV1 - Phạm Duy Lợi A54816) — đẩy lên nhánh main.
//
// NHIỆM VỤ CỦA 3 THÀNH VIÊN (chỉ sửa đúng hàm của mình, giữ nguyên phần còn lại):
//   - TV2 Nguyễn Thị Xuân Phương (xuanphuong-07) : runFCFS
//   - TV3 Đỗ Nguyễn Gia Vũ       (dogiavu)       : runRR
//   - TV4 Vũ Đình Tú             (Darkness2207)  : runRRImproved
//
// Yêu cầu đầu ra ScheduleResult:
//   - gantt: các khoảng [startTime, endTime], khoảng CPU rảnh có processId = "IDLE"
//   - processes: mỗi tiến trình phải được điền đủ:
//       remainingTime = 0, firstRunTime, finishTime,
//       waitingTime, responseTime, turnaroundTime
//   - cuối hàm: return finalizeResult(std::move(p), std::move(gantt));
// ===========================================================================

// ---------------------------------------------------------------------------
// Helper dùng chung — TV1 cung cấp sẵn, các thành viên KHÔNG sửa hàm này.
// - Gộp các khoảng Gantt liền kề cùng processId
// - Tính trung bình waiting / response / turnaround
// - Đếm contextSwitches (số khoảng không phải IDLE)
// - Kiểm tra tổng thời gian chạy == burstTime ban đầu
// ---------------------------------------------------------------------------
[[maybe_unused]]
static ScheduleResult finalizeResult(std::vector<Process> procs,
                                     std::vector<GanttItem> gantt) {
    ScheduleResult r;
    r.processes = std::move(procs);

    std::vector<GanttItem> merged;
    for (const auto& g : gantt) {
        if (g.endTime <= g.startTime) continue;
        if (!merged.empty() && merged.back().processId == g.processId) {
            merged.back().endTime = g.endTime;
        } else {
            merged.push_back(g);
        }
    }
    r.gantt = std::move(merged);

    const int n = static_cast<int>(r.processes.size());
    double sw = 0.0, sr = 0.0, st = 0.0;
    for (const auto& p : r.processes) {
        sw += p.waitingTime;
        sr += p.responseTime;
        st += p.turnaroundTime;
    }
    if (n > 0) {
        r.avgWaitingTime    = sw / n;
        r.avgResponseTime   = sr / n;
        r.avgTurnaroundTime = st / n;
    }

    for (const auto& g : r.gantt) {
        if (g.processId != "IDLE") ++r.contextSwitches;
    }

    for (const auto& p : r.processes) {
        int executed = 0;
        for (const auto& g : r.gantt) {
            if (g.processId == p.id) executed += (g.endTime - g.startTime);
        }
        if (executed != p.burstTime) {
            r.burstVerified = false;
            break;
        }
    }

    return r;
}

// ---------------------------------------------------------------------------
// TODO (TV2 - A55009 / xuanphuong-07): Cài đặt FCFS
// Gợi ý:
//   - stable_sort theo arrivalTime
//   - nếu time < arrivalTime: gantt.push_back({"IDLE", time, arrivalTime}); time = arrivalTime;
//   - cập nhật firstRunTime, finishTime, waitingTime, responseTime, turnaroundTime
//   - cuối hàm: return finalizeResult(std::move(p), std::move(gantt));
// ---------------------------------------------------------------------------
ScheduleResult runFCFS(const std::vector<Process>& input) {
    std::vector<Process> p = input;
    const int n = static_cast<int>(p.size());

    std::vector<int> order(n);
    std::iota(order.begin(), order.end(), 0);

    std::stable_sort(order.begin(), order.end(),
        [&](int a, int b) {
            return p[a].arrivalTime < p[b].arrivalTime;
        });

    std::vector<GanttItem> gantt;
    int time = 0;

    for (int idx : order) {
        if (time < p[idx].arrivalTime) {
            gantt.push_back({"IDLE", time, p[idx].arrivalTime});
            time = p[idx].arrivalTime;
        }

        const int start = time;
        const int end = start + p[idx].burstTime;

        p[idx].remainingTime = 0;
        p[idx].firstRunTime = start;
        p[idx].finishTime = end;
        p[idx].waitingTime = start - p[idx].arrivalTime;
        p[idx].responseTime = p[idx].firstRunTime - p[idx].arrivalTime;
        p[idx].turnaroundTime = end - p[idx].arrivalTime;

        gantt.push_back({p[idx].id, start, end});
        time = end;
    }

    return finalizeResult(std::move(p), std::move(gantt));
}
// ---------------------------------------------------------------------------
// Round Robin gốc (TV3 - A54588 / dogiavu):
//   - ready queue FIFO (std::deque<int>)
//   - khi lượng tử kết thúc tại thời điểm t: nạp các tiến trình có
//     arrivalTime <= t vào ready queue TRƯỚC khi đẩy tiến trình vừa chạy
//     trở lại cuối queue
//   - nếu ready queue rỗng: CPU chờ tới arrival kế tiếp, ghi Gantt "IDLE"
//   - cuối hàm: return finalizeResult(std::move(p), std::move(gantt));
// ---------------------------------------------------------------------------
ScheduleResult runRR(const std::vector<Process>& input, int q) {
    std::vector<Process> p = input;
    const int n = static_cast<int>(p.size());

    std::vector<int> order(n);
    std::iota(order.begin(), order.end(), 0);
    std::stable_sort(order.begin(), order.end(), [&](int a, int b) {
        return p[a].arrivalTime < p[b].arrivalTime;
    });

    std::deque<int> ready;
    std::vector<GanttItem> gantt;

    int idx = 0;
    int time = 0;
    int done = 0;

    auto addArrivals = [&](int t) {
        while (idx < n && p[order[idx]].arrivalTime <= t) {
            ready.push_back(order[idx]);
            ++idx;
        }
    };

    while (done < n) {
        addArrivals(time);

        if (ready.empty()) {
            if (idx < n) {
                const int nextArrival = p[order[idx]].arrivalTime;
                if (time < nextArrival) {
                    gantt.push_back({"IDLE", time, nextArrival});
                    time = nextArrival;
                }
                continue;
            }
            break;
        }

        int cur = ready.front();
        ready.pop_front();

        if (p[cur].firstRunTime == -1)
            p[cur].firstRunTime = time;

        const int slice = std::min(q, p[cur].remainingTime);
        const int start = time;

        time += slice;
        p[cur].remainingTime -= slice;

        gantt.push_back({p[cur].id, start, time});

        // Nạp tiến trình mới đến TRƯỚC khi đưa tiến trình vừa hết lượng tử vào cuối hàng đợi
        addArrivals(time);

        if (p[cur].remainingTime > 0) {
            ready.push_back(cur);
        } else {
            p[cur].finishTime     = time;
            p[cur].waitingTime    = p[cur].finishTime
                                    - p[cur].arrivalTime
                                    - p[cur].burstTime;
            p[cur].turnaroundTime = p[cur].finishTime - p[cur].arrivalTime;
            p[cur].responseTime   = p[cur].firstRunTime - p[cur].arrivalTime;
            ++done;
        }
    }

    return finalizeResult(std::move(p), std::move(gantt));
}

// ---------------------------------------------------------------------------
// TODO (TV4 - A54909 / Darkness2207): Cài đặt Round Robin cải tiến
// Gợi ý:
//   - trong ready queue, chọn tiến trình có remainingTime nhỏ nhất
//     (tie-break: arrivalTime nhỏ hơn, rồi thứ tự trong queue)
//   - phần còn lại giống RR gốc
//   - cuối hàm: return finalizeResult(std::move(p), std::move(gantt));
// ---------------------------------------------------------------------------
ScheduleResult runRRImproved(const std::vector<Process>& input, int q) {
    (void)input;
    (void)q;
    return ScheduleResult{}; // TODO: thay bằng cài đặt thật
}
