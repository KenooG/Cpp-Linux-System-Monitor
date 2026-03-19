#include <unistd.h>
#include <cctype>
#include <sstream>
#include <string>
#include <vector>

#include "process.h"
#include "linux_parser.h"

using std::string;
using std::to_string;
using std::vector;

Process::Process(int pid) : pid_(pid) {}


int Process::Pid() { return pid_; }


float Process::CpuUtilization() const {
  long total_jiffies = LinuxParser::ActiveJiffies(pid_); 
  long process_uptime = LinuxParser::UpTime(pid_);       
  
  if (process_uptime == 0) {
      return 0.0;
  }
  
  float cpu_usage = ((float)total_jiffies / sysconf(_SC_CLK_TCK)) / process_uptime;
  
  return cpu_usage;
}


string Process::Command() { 
    string finished = LinuxParser::Command(pid_);

    if(finished.length() > 40){
        return finished.substr(0, 40) + "...";
    }
    
    return finished; 
}


string Process::Ram() {
   string val = LinuxParser::Ram(pid_);
   
   if (val.empty()) return "0";
   
   long megabytes = std::stol(val) / 1024;

   return to_string(megabytes); 
}


string Process::User() {
     return LinuxParser::User(pid_); 
}


long int Process::UpTime() { 
    return LinuxParser::UpTime(pid_); 
}


bool Process::operator<(Process const& a) const { 
    return CpuUtilization() > a.CpuUtilization(); 
}