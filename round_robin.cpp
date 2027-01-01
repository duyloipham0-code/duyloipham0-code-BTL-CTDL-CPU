#include "scheduler.h"

#include <algorithm>
#include <deque>
#include <numeric>
#include <string>
#include <vector>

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
