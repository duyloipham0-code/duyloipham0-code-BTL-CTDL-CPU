#include "scheduler.h"

#include <algorithm>
#include <numeric>
#include <string>
#include <vector>

ScheduleResult runFCFS(const std::vector<Process>& input) {
    std::vector<Process> p = input;
    const int n = static_cast<int>(p.size());

    // Sắp xếp ổn định theo thời điểm đến tăng dần (giữ nguyên thứ tự file nếu bằng nhau)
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

    ScheduleResult r;
    r.processes = std::move(p);
    r.gantt     = std::move(gantt);

    double sw = 0.0, sr = 0.0, st = 0.0;
    for (const auto& proc : r.processes) {
        sw += proc.waitingTime;
        sr += proc.responseTime;
        st += proc.turnaroundTime;
    }
    if (n > 0) {
        r.avgWaitingTime    = sw / n;
        r.avgResponseTime   = sr / n;
        r.avgTurnaroundTime = st / n;
    }

    for (const auto& g : r.gantt) {
        if (g.processId != "IDLE") ++r.contextSwitches;
    }

    for (const auto& proc : r.processes) {
        int executed = 0;
        for (const auto& g : r.gantt) {
            if (g.processId == proc.id) {
                executed += (g.endTime - g.startTime);
            }
        }
        if (executed != proc.burstTime) {
            r.burstVerified = false;
            break;
        }
    }

    return r;
}
