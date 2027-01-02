#include "scheduler.h"

#include <algorithm>
#include <deque>
#include <iterator>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

// ===========================================================================
// Helper dùng chung (TV1 - Phạm Duy Lợi A54816)
// - Gộp các khoảng Gantt liền kề cùng processId
// - Tính trung bình waiting / response / turnaround
// - Đếm contextSwitches (số khoảng không phải IDLE)
// - Kiểm tra tổng thời gian chạy == burstTime ban đầu
// ===========================================================================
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

// ===========================================================================
// FCFS — TV2 Nguyễn Thị Xuân Phương (A55009 / xuanphuong-07)
// ===========================================================================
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

// ===========================================================================
// Round Robin gốc — TV3 Đỗ Nguyễn Gia Vũ (A54588 / dogiavu)
// ===========================================================================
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

// ===========================================================================
// Round Robin cải tiến — TV4 Vũ Đình Tú (A54909 / Darkness2207)
// ===========================================================================
ScheduleResult runRRImproved(const std::vector<Process>& input, int q) {
    if (input.empty() || q <= 0) {
        return ScheduleResult{};
    }

    std::vector<Process> p = input;
    for (auto& proc : p) {
        proc.remainingTime  = proc.burstTime;
        proc.firstRunTime   = -1;
        proc.finishTime     = -1;
        proc.waitingTime    = 0;
        proc.responseTime   = 0;
        proc.turnaroundTime = 0;
    }

    const int n = static_cast<int>(p.size());
    std::vector<int> order(n);
    std::iota(order.begin(), order.end(), 0);
    std::stable_sort(order.begin(), order.end(), [&](int a, int b) {
        return p[a].arrivalTime < p[b].arrivalTime;
    });

    std::deque<int> ready;
    std::vector<GanttItem> gantt;
    int nextIdx = 0;
    int time = 0;
    int completed = 0;

    auto addArrivals = [&](int t) {
        while (nextIdx < n && p[order[nextIdx]].arrivalTime <= t) {
            ready.push_back(order[nextIdx]);
            ++nextIdx;
        }
    };

    addArrivals(time);

    while (completed < n) {
        if (ready.empty()) {
            const int nextArrival = p[order[nextIdx]].arrivalTime;
            if (time < nextArrival) {
                gantt.push_back({"IDLE", time, nextArrival});
                time = nextArrival;
            }
            addArrivals(time);
            continue;
        }

        auto best = ready.begin();
        for (auto it = std::next(ready.begin()); it != ready.end(); ++it) {
            const int id = *it;
            const int bestId = *best;
            if (p[id].remainingTime < p[bestId].remainingTime ||
                (p[id].remainingTime == p[bestId].remainingTime &&
                 p[id].arrivalTime < p[bestId].arrivalTime)) {
                best = it;
            }
        }
        const int cur = *best;
        ready.erase(best);

        if (p[cur].firstRunTime == -1) {
            p[cur].firstRunTime = time;
        }

        const int slice = std::min(q, p[cur].remainingTime);
        const int start = time;
        time += slice;
        p[cur].remainingTime -= slice;
        gantt.push_back({p[cur].id, start, time});

        addArrivals(time);

        if (p[cur].remainingTime == 0) {
            p[cur].finishTime     = time;
            p[cur].turnaroundTime = p[cur].finishTime - p[cur].arrivalTime;
            p[cur].waitingTime    = p[cur].turnaroundTime - p[cur].burstTime;
            p[cur].responseTime   = p[cur].firstRunTime - p[cur].arrivalTime;
            ++completed;
        } else {
            ready.push_back(cur);
        }
    }

    return finalizeResult(std::move(p), std::move(gantt));
}