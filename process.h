#ifndef PROCESS_H
#define PROCESS_H

#include <string>
#include <vector>

struct Process {
    std::string id;
    int arrivalTime     = 0;
    int burstTime       = 0;
    int remainingTime   = 0;
    int firstRunTime    = -1;
    int finishTime      = -1;
    int waitingTime     = 0;
    int responseTime    = 0;
    int turnaroundTime  = 0;
};

struct GanttItem {
    std::string processId;
    int startTime = 0;
    int endTime   = 0;
};

// CHỈ KHAI BÁO MỘT LẦN DUY NHẤT
struct ScheduleResult {
    std::vector<GanttItem> gantt;
    std::vector<Process>   processes;

    double avgWaitingTime    = 0.0;
    double avgResponseTime   = 0.0;
    double avgTurnaroundTime = 0.0;

    int  contextSwitches = 0;     // số lượt cấp CPU / số lần đổi tiến trình
    bool burstVerified   = true;  // tổng thời gian chạy == burstTime ban đầu
};

#endif // PROCESS_H