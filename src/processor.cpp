#include "processor.h"
#include "linux_parser.h"


float Processor::Utilization() { 
    

    long active = LinuxParser::ActiveJiffies();
    long total = LinuxParser::Jiffies();

    if (total == 0) return 0.0;

    return (float)active / total;
    
    return 0.0; }