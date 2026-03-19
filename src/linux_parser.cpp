#include <dirent.h>
#include <unistd.h>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include "linux_parser.h"

using std::stof;
using std::string;
using std::to_string;
using std::vector;

string LinuxParser::OperatingSystem() {
  string line, key, value;
  std::ifstream filestream(kOSPath);
  if (filestream.is_open()) {
    while (std::getline(filestream, line)) {
      std::replace(line.begin(), line.end(), ' ', '_');
      std::replace(line.begin(), line.end(), '=', ' ');
      std::replace(line.begin(), line.end(), '"', ' ');
      std::istringstream linestream(line);
      while (linestream >> key >> value) {
        if (key == "PRETTY_NAME") {
          std::replace(value.begin(), value.end(), '_', ' ');
          return value;
        }
      }
    }
  }
  return value;
}

string LinuxParser::Kernel() {
  string os, kernel, version, line;
  std::ifstream stream(kProcDirectory + kVersionFilename);
  if (stream.is_open()) {
    std::getline(stream, line);
    std::istringstream linestream(line);
    linestream >> os >> version >> kernel;
  }
  return kernel;
}

vector<int> LinuxParser::Pids() {
  vector<int> pids;
  DIR* directory = opendir(kProcDirectory.c_str());
  struct dirent* file;
  while ((file = readdir(directory)) != nullptr) {
    if (file->d_type == DT_DIR) {
      string filename(file->d_name);
      if (std::all_of(filename.begin(), filename.end(), isdigit)) {
        pids.push_back(stoi(filename));
      }
    }
  }
  closedir(directory);
  return pids;
}

float LinuxParser::MemoryUtilization() { 
  string line, key;
  float value, memTotal = 0.0, memFree = 0.0;
  std::ifstream filestream(kProcDirectory + kMeminfoFilename);
  if (filestream.is_open()) {
    while (std::getline(filestream, line)) {
      std::istringstream linestream(line);
      if (linestream >> key >> value) {
        if (key == "MemTotal:") memTotal = value;
        else if (key == "MemFree:") memFree = value;
      }
      if (memTotal > 0 && memFree > 0) break; 
    }
  }
  return (memTotal == 0) ? 0.0 : (memTotal - memFree) / memTotal; 
}

long LinuxParser::UpTime() { 
  string line;
  long totalTime = 0;
  std::ifstream filestream(kProcDirectory + kUptimeFilename);
  if (filestream.is_open() && std::getline(filestream, line)) {
    std::istringstream linestream(line);
    linestream >> totalTime;
  }
  return totalTime;
}

long LinuxParser::Jiffies() {
  vector<string> data = CpuUtilization();
  long total = 0;
  for (const auto& number : data) total += stol(number);
  return total; 
}

long LinuxParser::ActiveJiffies(int pid) { 
  string line, number;
  vector<string> data;
  std::ifstream filestream(kProcDirectory + std::to_string(pid) + kStatFilename);
  if (filestream.is_open() && std::getline(filestream, line)) {
    std::istringstream linestream(line);
    while (linestream >> number) data.push_back(number);
    if (data.size() >= 17) {
      return stol(data[13]) + stol(data[14]) + stol(data[15]) + stol(data[16]);
    }
  }
  return 0; 
}

long LinuxParser::ActiveJiffies() { return Jiffies() - IdleJiffies(); }

long LinuxParser::IdleJiffies() { 
  vector<string> data = CpuUtilization();
  if (data.size() >= kIOwait_) {
    return stol(data[kIdle_]) + stol(data[kIOwait_]);
  }
  return 0;
}

vector<string> LinuxParser::CpuUtilization() { 
  string line, cpu_label, value;
  vector<string> cpu_values;
  std::ifstream filestream(kProcDirectory + kStatFilename);
  if (filestream.is_open() && std::getline(filestream, line)) {
    std::istringstream linestream(line);
    linestream >> cpu_label;
    while (linestream >> value) cpu_values.push_back(value);
  }
  return cpu_values; 
}

int LinuxParser::TotalProcesses() { 
  string line, key;
  int total = 0;
  std::ifstream filestream(kProcDirectory + kStatFilename);
  if (filestream.is_open()) {
    while (std::getline(filestream, line)) {
      std::istringstream linestream(line);
      if (linestream >> key && key == "processes") {
        linestream >> total;
        break;
      }
    }
  }
  return total; 
}

int LinuxParser::RunningProcesses() {
  string line, key;
  int total = 0;
  std::ifstream filestream(kProcDirectory + kStatFilename);
  if (filestream.is_open()) {
    while (std::getline(filestream, line)) {
      std::istringstream linestream(line);
      if (linestream >> key && key == "procs_running") {
        linestream >> total;
        break;
      }
    }
  }
  return total; 
}

string LinuxParser::Command(int pid) { 
  string line;
  std::ifstream filestream(kProcDirectory + std::to_string(pid) + kCmdlineFilename);
  if (filestream.is_open()) std::getline(filestream, line);
  return line; 
}

string LinuxParser::Ram(int pid) { 
  string line, key, value;
  std::ifstream filestream(kProcDirectory + std::to_string(pid) + kStatusFilename);
  if (filestream.is_open()) {
    while (std::getline(filestream, line)) {
      std::istringstream linestream(line);
      if (linestream >> key && key == "VmRSS:") {
        linestream >> value;
        break;
      }
    }
  }
  return value; 
}

string LinuxParser::Uid(int pid) { 
  string line, key, value;
  std::ifstream filestream(kProcDirectory + std::to_string(pid) + kStatusFilename);
  if (filestream.is_open()) {
    while (std::getline(filestream, line)) {
      std::istringstream linestream(line);
      if (linestream >> key && key == "Uid:") {
        linestream >> value;
        break;
      }
    }
  }
  return value; 
}

string LinuxParser::User(int pid) {
  string line, targetUid = Uid(pid), username, x, uid;
  std::ifstream filestream(kPasswordPath);
  if (filestream.is_open()) {
    while (std::getline(filestream, line)) {
      std::replace(line.begin(), line.end(), ':', ' ');
      std::istringstream streamline(line);
      if (streamline >> username >> x >> uid && uid == targetUid) return username;
    }
  }
  return "";
}

long LinuxParser::UpTime(int pid) { 
  string line, value;
  vector<string> values;
  std::ifstream filestream(kProcDirectory + std::to_string(pid) + kStatFilename);
  if (filestream.is_open() && std::getline(filestream, line)) {
    std::istringstream streamline(line);
    while (streamline >> value) values.push_back(value);
    if (values.size() >= 22) {
      return UpTime() - (stol(values[21]) / sysconf(_SC_CLK_TCK));
    }
  }
  return 0; 
}