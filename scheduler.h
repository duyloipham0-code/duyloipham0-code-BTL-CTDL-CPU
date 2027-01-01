#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "process.h"
#include <vector>

// FCFS: phục vụ theo thứ tự đến, chạy đến khi hoàn thành.
ScheduleResult runFCFS(const std::vector<Process>& input);

// Round Robin gốc với lượng tử q.
ScheduleResult runRR(const std::vector<Process>& input, int q);

// Round Robin cải tiến (chọn tiến trình có remainingTime nhỏ nhất
// trong ready queue). Dùng cho phần "cải tiến" của đề tài.
ScheduleResult runRRImproved(const std::vector<Process>& input, int q);

#endif // SCHEDULER_H