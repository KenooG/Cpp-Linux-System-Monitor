# C++ Linux System Monitor (htop-clone)

## Description

A real-time Linux system monitor that tracks hardware metrics and active processes, providing an interactive terminal interface similar to the `htop` utility. The application functions by parsing the `/proc` virtual filesystem to retrieve live data directly from the Linux kernel.

This project was developed as part of the Udacity C++ Nanodegree program. I was responsible for implementing the core system parsing logic, including memory utilization, CPU jiffies calculation, and the process sorting mechanism.

## Key Technical Implementations

* **System Parsing:** Direct extraction of data from `/proc/meminfo`, `/proc/stat`, and `/proc/uptime` to monitor global system health.
* **Process Management:** Implementation of logic to aggregate data for individual processes (PID, User, RAM, CPU usage) by parsing `/proc/[PID]` directories.
* **Interactive UI:** Utilization of the **Ncurses** library to create a dynamic, multi-window terminal display that updates in real-time.
* **OOP Architecture:** Design of a modular class structure (`System`, `Process`, `Processor`) to encapsulate system components and ensure clean data flow.

## Dependencies

* **CMake** >= 3.8
* **make** >= 4.1
* **gcc/g++** >= 7.4.0
* **ncurses** library (Required for UI rendering)

## Building the Project

From the root directory of the project, run the following commands to compile the source code:

    mkdir -p build
    cd build
    cmake ..
    make

## Running the Application

After a successful build, you can run the monitor executable from the build directory:

    ./monitor

**Note:** To exit the application and return to the terminal, press `Ctrl + C`.

## Screenshots

### Real-time System Overview
![Monitor Demo](./instruction_images/monitor_demo.png)

## Credits and License

The UI framework and basic project structure are provided by Udacity. The implementation of the Linux parser and system logic are my original contributions. This project is distributed under the terms of the Creative Commons Attribution-NonCommercial-NoDerivs 3.0 License.