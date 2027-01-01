#ifndef IO_HANDLER_H
#define IO_HANDLER_H

#include "process.h"
#include <string>
#include <vector>

// File format:
//   n q
//   PID arrival burst
//   ...
// Trả về true nếu đọc thành công.
// q đọc từ file được trả về qua tham chiếu qFromFile.
bool readProcessesFromFile(const std::string& filePath,
                           std::vector<Process>& processes,
                           int& qFromFile);

bool validateQuantum(int q);

#endif // IO_HANDLER_H