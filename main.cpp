#include "process.h"
#include "io_handler.h"
#include "scheduler.h"

#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include <climits>

static void printGantt(const std::vector<GanttItem>& gantt) {
    const size_t LIMIT = 80;
    const size_t n = std::min(gantt.size(), LIMIT);

    std::cout << "  ";
    for (size_t i = 0; i < n; ++i) {
        std::cout << "| " << gantt[i].processId
                  << " [" << gantt[i].startTime
                  << "-" << gantt[i].endTime << "] ";
    }
    if (gantt.size() > LIMIT) {
        std::cout << "| ... (" << (gantt.size() - LIMIT) << " khoảng nữa) ";
    }
    std::cout << "|\n";
}

static void printProcessTable(const std::vector<Process>& procs) {
    const size_t LIMIT = 60;
    const size_t n = std::min(procs.size(), LIMIT);

    std::cout << std::left
              << std::setw(8)  << "ID"
              << std::setw(9)  << "Arrival"
              << std::setw(8)  << "Burst"
              << std::setw(10) << "FirstRun"
              << std::setw(9)  << "Finish"
              << std::setw(8)  << "Wait"
              << std::setw(10) << "Response"
              << std::setw(12) << "Turnaround" << "\n";
    std::cout << std::string(74, '-') << "\n";

    for (size_t i = 0; i < n; ++i) {
        const auto& p = procs[i];
        std::cout << std::left
                  << std::setw(8)  << p.id
                  << std::setw(9)  << p.arrivalTime
                  << std::setw(8)  << p.burstTime
                  << std::setw(10) << p.firstRunTime
                  << std::setw(9)  << p.finishTime
                  << std::setw(8)  << p.waitingTime
                  << std::setw(10) << p.responseTime
                  << std::setw(12) << p.turnaroundTime << "\n";
    }
    if (procs.size() > LIMIT) {
        std::cout << "... (" << (procs.size() - LIMIT)
                  << " dòng nữa, không in hết để tránh quá dài)\n";
    }
}

static void printSummary(const std::string& name,
                         const ScheduleResult& r,
                         double elapsedMs) {
    std::cout << "\n===== " << name << " =====\n";
    std::cout << "Biểu đồ Gantt:\n";
    printGantt(r.gantt);

    std::cout << "\nBảng tiến trình:\n";
    printProcessTable(r.processes);

    std::cout << std::fixed << std::setprecision(3);
    std::cout << "\nThời gian chờ trung bình      : " << r.avgWaitingTime    << "\n";
    std::cout << "Thời gian phản hồi trung bình : " << r.avgResponseTime   << "\n";
    std::cout << "Thời gian lưu trung bình      : " << r.avgTurnaroundTime << "\n";
    std::cout << "Số lần đổi tiến trình         : " << r.contextSwitches   << "\n";
    std::cout << "Kiểm tra tổng thời gian chạy  : "
              << (r.burstVerified ? "[OK] Khớp burstTime ban đầu"
                                  : "[LỖI] Có tiến trình không khớp burstTime")
              << "\n";
    std::cout << "Thời gian thực thi            : " << elapsedMs           << " ms\n";
}

static void printFcfsVsRrDifference(const ScheduleResult& fcfs,
                                    const ScheduleResult& rr) {
    std::cout << "\n--- Chênh lệch FCFS → RR theo từng tiến trình ---\n";
    std::cout << std::left
              << std::setw(8)  << "ID"
              << std::setw(14) << "Wait FCFS"
              << std::setw(14) << "Wait RR"
              << std::setw(16) << "Chênh (RR-FCFS)"
              << std::setw(14) << "Resp FCFS"
              << std::setw(14) << "Resp RR" << "\n";
    std::cout << std::string(80, '-') << "\n";

    std::string earlier = "", longer = "";
    int minDelta = INT_MAX, maxDelta = INT_MIN;

    for (size_t i = 0; i < fcfs.processes.size() && i < rr.processes.size(); ++i) {
        const auto& a = fcfs.processes[i];
        const auto& b = rr.processes[i];
        int delta = b.waitingTime - a.waitingTime;

        if (delta < minDelta) { minDelta = delta; earlier = b.id; }
        if (delta > maxDelta) { maxDelta = delta; longer  = b.id; }

        std::cout << std::left
                  << std::setw(8)  << b.id
                  << std::setw(14) << a.waitingTime
                  << std::setw(14) << b.waitingTime
                  << std::setw(16) << delta
                  << std::setw(14) << a.responseTime
                  << std::setw(14) << b.responseTime << "\n";
    }

    std::cout << "\nNhận xét nhanh: ";
    if (!earlier.empty())
        std::cout << "Tiến trình được phục vụ sớm hơn rõ nhất khi chuyển sang RR: "
                  << earlier << " (giảm " << -minDelta << " đơn vị chờ). ";
    if (!longer.empty())
        std::cout << "Tiến trình phải chờ lâu hơn: " << longer
                  << " (tăng " << maxDelta << " đơn vị chờ).";
    std::cout << "\n";
}

static void compareTwoQuantums(const std::vector<Process>& procs,
                               int q1, int q2) {
    auto t0 = std::chrono::high_resolution_clock::now();
    ScheduleResult r1 = runRR(procs, q1);
    auto t1 = std::chrono::high_resolution_clock::now();
    double ms1 = std::chrono::duration<double, std::milli>(t1 - t0).count();

    auto t2 = std::chrono::high_resolution_clock::now();
    ScheduleResult r2 = runRR(procs, q2);
    auto t3 = std::chrono::high_resolution_clock::now();
    double ms2 = std::chrono::duration<double, std::milli>(t3 - t2).count();

    std::cout << "\n========== SO SÁNH 2 LƯỢNG TỬ ==========\n";
    printSummary("Round Robin q1 = " + std::to_string(q1), r1, ms1);
    printSummary("Round Robin q2 = " + std::to_string(q2), r2, ms2);

    std::cout << "\n--- Bảng đối chiếu q1 vs q2 ---\n";
    std::cout << std::left
              << std::setw(12) << "Chỉ số"
              << std::setw(18) << ("q1 = " + std::to_string(q1))
              << std::setw(18) << ("q2 = " + std::to_string(q2)) << "\n";
    std::cout << std::string(50, '-') << "\n";
    std::cout << std::setw(12) << "Wait TB"    << std::setw(18) << r1.avgWaitingTime
              << std::setw(18) << r2.avgWaitingTime << "\n";
    std::cout << std::setw(12) << "Resp TB"    << std::setw(18) << r1.avgResponseTime
              << std::setw(18) << r2.avgResponseTime << "\n";
    std::cout << std::setw(12) << "Turn TB"    << std::setw(18) << r1.avgTurnaroundTime
              << std::setw(18) << r2.avgTurnaroundTime << "\n";
    std::cout << std::setw(12) << "Đổi tiến trình" << std::setw(18)
              << r1.contextSwitches << std::setw(18) << r2.contextSwitches << "\n";
    std::cout << std::setw(12) << "Time (ms)"  << std::setw(18) << ms1
              << std::setw(18) << ms2 << "\n";
}

int main() {
    std::vector<Process> processes;
    std::string filePath;
    int  q = -1;
    bool hasData = false;
    bool hasQ    = false;

    while (true) {
        std::cout << "\n================= MENU =================\n";
        std::cout << "1. Nhập đường dẫn file dữ liệu mới\n";
        std::cout << "2. Nhập / đổi lượng tử thời gian q\n";
        std::cout << "3. Chạy FCFS\n";
        std::cout << "4. Chạy Round Robin gốc\n";
        std::cout << "5. Chạy Round Robin cải tiến\n";
        std::cout << "6. So sánh 3 phiên bản + đo thời gian\n";
        std::cout << "7. So sánh hai lượng tử q1 vs q2 (Round Robin)\n";
        std::cout << "0. Thoát\n";
        std::cout << "----------------------------------------\n";
        std::cout << "File hiện tại : "
                  << (hasData ? (filePath + " (" +
                                 std::to_string(processes.size()) +
                                 " tiến trình)")
                              : "(chưa có)") << "\n";
        std::cout << "Lượng tử q    : "
                  << (hasQ ? std::to_string(q) : "(chưa có)") << "\n";
        std::cout << "Chọn: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Lựa chọn không hợp lệ.\n";
            continue;
        }
        std::cin.ignore(10000, '\n');

        switch (choice) {
        case 1: {
            std::cout << "Nhập đường dẫn file: ";
            std::string path;
            std::getline(std::cin, path);

            size_t b = path.find_first_not_of(" \t\r\n");
            if (b == std::string::npos) {
                std::cout << "Đường dẫn rỗng.\n";
                break;
            }
            size_t e = path.find_last_not_of(" \t\r\n");
            path = path.substr(b, e - b + 1);

            std::vector<Process> tmp;
            int fileQ = -1;

            if (readProcessesFromFile(path, tmp, fileQ)) {
                processes = std::move(tmp);
                filePath  = path;
                q         = fileQ;
                hasData   = true;
                hasQ      = true;
                std::cout << "[OK] Đã đọc " << processes.size()
                          << " tiến trình, q mặc định = " << q
                          << " từ '" << filePath << "'\n";
            }
            break;
        }

        case 2: {
            std::cout << "Nhập lượng tử q: ";
            int v;
            if (!(std::cin >> v)) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Giá trị không hợp lệ.\n";
                break;
            }
            std::cin.ignore(10000, '\n');

            if (validateQuantum(v)) {
                q    = v;
                hasQ = true;
                std::cout << "[OK] q = " << q << "\n";
            }
            break;
        }

        case 3: {
            if (!hasData) { std::cout << "Chưa có dữ liệu.\n"; break; }

            auto t0 = std::chrono::high_resolution_clock::now();
            ScheduleResult r = runFCFS(processes);
            auto t1 = std::chrono::high_resolution_clock::now();

            double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
            printSummary("FCFS", r, ms);
            break;
        }

        case 4: {
            if (!hasData) { std::cout << "Chưa có dữ liệu.\n"; break; }
            if (!hasQ)    { std::cout << "Chưa có q.\n"; break; }

            auto t0 = std::chrono::high_resolution_clock::now();
            ScheduleResult r = runRR(processes, q);
            auto t1 = std::chrono::high_resolution_clock::now();

            double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
            printSummary("Round Robin gốc (q = " + std::to_string(q) + ")",
                         r, ms);
            break;
        }

        case 5: {
            if (!hasData) { std::cout << "Chưa có dữ liệu.\n"; break; }
            if (!hasQ)    { std::cout << "Chưa có q.\n"; break; }

            auto t0 = std::chrono::high_resolution_clock::now();
            ScheduleResult r = runRRImproved(processes, q);
            auto t1 = std::chrono::high_resolution_clock::now();

            double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
            printSummary("Round Robin cải tiến (q = " + std::to_string(q) + ")",
                         r, ms);
            break;
        }

        case 6: {
            if (!hasData) { std::cout << "Chưa có dữ liệu.\n"; break; }
            if (!hasQ)    { std::cout << "Chưa có q.\n"; break; }

            std::vector<ScheduleResult> res(3);
            std::vector<double> times(3);

            {
                auto t0 = std::chrono::high_resolution_clock::now();
                res[0] = runFCFS(processes);
                auto t1 = std::chrono::high_resolution_clock::now();
                times[0] = std::chrono::duration<double, std::milli>(t1 - t0).count();
            }
            {
                auto t0 = std::chrono::high_resolution_clock::now();
                res[1] = runRR(processes, q);
                auto t1 = std::chrono::high_resolution_clock::now();
                times[1] = std::chrono::duration<double, std::milli>(t1 - t0).count();
            }
            {
                auto t0 = std::chrono::high_resolution_clock::now();
                res[2] = runRRImproved(processes, q);
                auto t1 = std::chrono::high_resolution_clock::now();
                times[2] = std::chrono::duration<double, std::milli>(t1 - t0).count();
            }

            printSummary("FCFS", res[0], times[0]);
            printSummary("Round Robin gốc", res[1], times[1]);
            printSummary("Round Robin cải tiến", res[2], times[2]);

            std::cout << "\n========== BẢNG TỔNG HỢP ==========\n";
            std::cout << std::left
                      << std::setw(28) << "Thuật toán"
                      << std::setw(12) << "Wait TB"
                      << std::setw(12) << "Resp TB"
                      << std::setw(12) << "Turn TB"
                      << std::setw(12) << "Time (ms)" << "\n";
            std::cout << std::string(76, '-') << "\n";
            std::cout << std::fixed << std::setprecision(3);

            const char* names[3] = {
                "FCFS",
                "Round Robin gốc",
                "Round Robin cải tiến"
            };

            for (int i = 0; i < 3; ++i) {
                std::cout << std::left
                          << std::setw(28) << names[i]
                          << std::setw(12) << res[i].avgWaitingTime
                          << std::setw(12) << res[i].avgResponseTime
                          << std::setw(12) << res[i].avgTurnaroundTime
                          << std::setw(12) << times[i] << "\n";
            }
            printFcfsVsRrDifference(res[0], res[1]);
            break;
        }
            case 7: {
            if (!hasData) { std::cout << "Chưa có dữ liệu.\n"; break; }
            if (!hasQ)    { std::cout << "Chưa có q.\n"; break; }

            int q2;
            std::cout << "Nhập lượng tử thứ hai q2: ";
            if (!(std::cin >> q2)) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Giá trị không hợp lệ.\n";
                break;
            }
            std::cin.ignore(10000, '\n');
            if (!validateQuantum(q2)) break;

            compareTwoQuantums(processes, q, q2);
            break;
        }
        case 0:
            std::cout << "Tạm biệt!\n";
            return 0;

        default:
            std::cout << "Lựa chọn không hợp lệ.\n";
        }
    }
}