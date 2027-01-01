#include "scheduler.h"

#include <algorithm>
#include <numeric>
#include <string>
#include <vector>

using namespace std;

ScheduleResult runFCFS(const vector<Process>& input) {
    vector<Process> p = input;
    const int n = static_cast<int>(p.size());
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    stable_sort(order.begin(), order.end(), [&](int a, int b) {
        return p[a].arrivalTime < p[b].arrivalTime;
    });

    vector<GanttItem> gantt;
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

    ScheduleResult r;
    r.processes = move(p);
    r.gantt = move(gantt);
  
    double sw = 0.0, sr = 0.0, st = 0.0;
    for (const auto& proc : r.processes) {
        sw += proc.waitingTime;
        sr += proc.responseTime;
        st += proc.turnaroundTime;
    }

    if (n > 0) {
        r.avgWaitingTime = sw / n;
        r.avgResponseTime = sr / n;
        r.avgTurnaroundTime = st / n;
    }

    for (const auto& g : r.gantt) {
        if (g.processId != "IDLE") {
            ++r.contextSwitches;
        }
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
