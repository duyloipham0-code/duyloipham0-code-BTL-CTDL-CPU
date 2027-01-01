#include "io_handler.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <set>
#include <string>

static std::string trim(const std::string& s) {
    // Bỏ BOM UTF-8 (EF BB BF) nếu có ở đầu chuỗi — thường gặp khi file
    // được lưu bằng Notepad Windows ở định dạng UTF-8 with BOM.
    if (s.size() >= 3 &&
        static_cast<unsigned char>(s[0]) == 0xEF &&
        static_cast<unsigned char>(s[1]) == 0xBB &&
        static_cast<unsigned char>(s[2]) == 0xBF) {
        return trim(s.substr(3));
    }
    const size_t b = s.find_first_not_of(" \t\r\n");
    if (b == std::string::npos) return "";
    const size_t e = s.find_last_not_of(" \t\r\n");
    return s.substr(b, e - b + 1);
}

static bool parseProcessLine(const std::string& line, Process& p, std::string& error) {
    std::istringstream iss(line);
    std::string id;
    long long arrival = 0, burst = 0;

    if (!(iss >> id >> arrival >> burst)) {
        error = "Định dạng sai (cần: <PID> <arrivalTime> <burstTime>)";
        return false;
    }

    std::string extra;
    if (iss >> extra) {
        error = "Dữ liệu thừa trên dòng: '" + extra + "'";
        return false;
    }

    if (arrival < 0) {
        error = "Thời điểm đến (arrivalTime) phải >= 0 — nhận được "
                + std::to_string(arrival);
        return false;
    }

    if (burst <= 0) {
        error = "Thời gian CPU (burstTime) phải > 0 — nhận được "
                + std::to_string(burst);
        return false;
    }

    p.id             = id;
    p.arrivalTime    = static_cast<int>(arrival);
    p.burstTime      = static_cast<int>(burst);
    p.remainingTime  = p.burstTime;
    p.firstRunTime   = -1;
    p.finishTime     = -1;
    p.waitingTime    = 0;
    p.responseTime   = 0;
    p.turnaroundTime = 0;
    return true;
}

bool readProcessesFromFile(const std::string& filePath,
                           std::vector<Process>& processes,
                           int& qFromFile) {
    processes.clear();
    qFromFile = -1;

    std::ifstream fin(filePath);
    if (!fin.is_open()) {
        std::cerr << "[LỖI] Không thể mở file dữ liệu: '" << filePath << "'\n";
        return false;
    }

    std::string line;
    int lineNo = 0;
    bool hasHeader = false;

    long long n = 0;
    long long q = 0;

    while (std::getline(fin, line)) {
        ++lineNo;
        const std::string t = trim(line);
        if (t.empty() || t[0] == '#') continue;

        std::istringstream iss(t);
        if (!(iss >> n >> q)) {
            std::cerr << "[LỖI] Dòng " << lineNo
                      << ": header phải có dạng '<n> <q>'\n";
            return false;
        }

        std::string extra;
        if (iss >> extra) {
            std::cerr << "[LỖI] Dòng " << lineNo
                      << ": header có dữ liệu thừa '" << extra << "'\n";
            return false;
        }

        hasHeader = true;
        break;
    }

    if (!hasHeader) {
        std::cerr << "[LỖI] File không có dòng header '<n> <q>'.\n";
        return false;
    }

    if (n <= 0) {
        std::cerr << "[LỖI] Số tiến trình n phải > 0 — nhận được n = "
                  << n << "\n";
        return false;
    }

    if (q <= 0) {
        std::cerr << "[LỖI] Lượng tử thời gian q phải > 0 — nhận được q = "
                  << q << "\n";
        return false;
    }

    qFromFile = static_cast<int>(q);

    std::vector<std::string> errors;
    std::set<std::string> seenIds;
    int count = 0;

    while (std::getline(fin, line)) {
        ++lineNo;
        const std::string t = trim(line);
        if (t.empty() || t[0] == '#') continue;

        ++count;

        Process p;
        std::string err;
        if (!parseProcessLine(t, p, err)) {
            errors.push_back("Dòng " + std::to_string(lineNo) + ": " + err);
            continue;
        }

        if (seenIds.count(p.id)) {
            errors.push_back("Dòng " + std::to_string(lineNo)
                             + ": mã tiến trình bị trùng '" + p.id + "'");
            continue;
        }

        seenIds.insert(p.id);
        processes.push_back(p);
    }

    if (count != static_cast<int>(n)) {
        errors.push_back("Số dòng tiến trình không khớp header: header n = "
                         + std::to_string(n) + ", thực tế đọc được "
                         + std::to_string(count) + " dòng");
    }

    if (!errors.empty()) {
        std::cerr << "[LỖI] File dữ liệu '" << filePath << "' không hợp lệ:\n";
        for (const auto& e : errors)
            std::cerr << "  - " << e << "\n";
        processes.clear();
        qFromFile = -1;
        return false;
    }

    if (processes.empty()) {
        std::cerr << "[LỖI] File không chứa tiến trình nào hợp lệ.\n";
        return false;
    }

    return true;
}

bool validateQuantum(int q) {
    if (q <= 0) {
        std::cerr << "[LỖI] Lượng tử thời gian q phải > 0 — nhận được q = "
                  << q << "\n";
        return false;
    }
    return true;
}