#include "scheduler.h"

#include <algorithm>
#include <deque>
#include <numeric>
#include <string>

static ScheduleResult finalizeResult(std::vector<Process> procs,
                                     std::vector<GanttItem> gantt) {
    ScheduleResult r;
    r.processes = std::move(procs);
    r.gantt     = std::move(gantt);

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

    // Đếm số lượt cấp CPU (mỗi khoảng Gantt không phải IDLE)
    for (const auto& g : r.gantt) {
        if (g.processId != "IDLE") ++r.contextSwitches;
    }

    // Kiểm tra tổng thời gian thực sự chạy của từng PID == burstTime
    for (const auto& p : r.processes) {
        int executed = 0;
        for (const auto& g : r.gantt) {
            if (g.processId == p.id) {
                executed += (g.endTime - g.startTime);
            }
        }
        if (executed != p.burstTime) {
            r.burstVerified = false;
            break;
        }
    }

    return r;
}

// ===========================================================================
// FCFS
// ===========================================================================
ScheduleResult runFCFS(const std::vector<Process>& input) {
    std::vector<Process> p = input;
    const int n = static_cast<int>(p.size());

    std::vector<int> order(n);
    std::iota(order.begin(), order.end(), 0);

    std::stable_sort(order.begin(), order.end(), [&](int a, int b) {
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
        const int end   = start + p[idx].burstTime;

        p[idx].remainingTime  = 0;
        p[idx].firstRunTime   = start;
        p[idx].finishTime     = end;
        p[idx].waitingTime    = start - p[idx].arrivalTime;
        p[idx].responseTime   = p[idx].firstRunTime - p[idx].arrivalTime;
        p[idx].turnaroundTime = end - p[idx].arrivalTime;

        gantt.push_back({p[idx].id, start, end});
        time = end;
    }

    return finalizeResult(std::move(p), std::move(gantt));
}

// ===========================================================================
// Round Robin - phần dùng chung cho cả bản gốc và bản cải tiến
// ===========================================================================
static ScheduleResult runRRImpl(const std::vector<Process>& input,
                                int q,
                                bool improved) {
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

        int cur = -1;
        if (!improved) {
            cur = ready.front();
            ready.pop_front();
        } else {
            auto best = ready.begin();
            for (auto it = ready.begin(); it != ready.end(); ++it) {
                const int a = *it;
                const int b = *best;
                if (p[a].remainingTime < p[b].remainingTime ||
                    (p[a].remainingTime == p[b].remainingTime &&
                     p[a].arrivalTime < p[b].arrivalTime)) {
                    best = it;
                }
            }
            cur = *best;
            ready.erase(best);
        }

        if (p[cur].firstRunTime == -1)
            p[cur].firstRunTime = time;

        const int slice = std::min(q, p[cur].remainingTime);
        const int start = time;

        time += slice;
        p[cur].remainingTime -= slice;

        gantt.push_back({p[cur].id, start, time});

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

ScheduleResult runRR(const std::vector<Process>& input, int q) {
    return runRRImpl(input, q, false);
}

ScheduleResult runRRImproved(const std::vector<Process>& input, int q) {
    return runRRImpl(input, q, true);
}