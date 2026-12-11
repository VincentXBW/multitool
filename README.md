# Windows Native C++ Multitool

A lightweight, native Win32 desktop control panel written in C++ for organizing and executing Windows CLI commands from a clean graphical interface.

## Features

* **Categorized Command Tree:** Classic Windows expandable tree view on the left panel to organize commands into folders.
* **Command Inspector:** Displays the selected tool's title and description in the top-right panel.
* **Three Execution Modes:**
  * **Run:** Executes the command silently in the background and streams live output directly into the embedded terminal (automatically clearing previous output on each run).
  * **Run as Admin:** Triggers a Windows UAC elevation prompt and runs the command with Administrator privileges.
  * **Separate CMD:** Opens an independent, persistent `cmd.exe` window running the command.
* **Zero External Dependencies:** Built purely with standard C++ and the native Windows API (`windows.h`, `commctrl.h`).

## Building from Source

### Prerequisites
* Windows OS
* A C++ compiler with Win32 support (e.g., MinGW-w64 `g++` or MSVC)

### Compile with MinGW (`g++`)
Run the following command in your project directory:

```bash
g++ main.cpp -o main.exe -mwindows -lcomctl32
```

* `-mwindows`: Builds the application as a native GUI app without a background console window.
* `-lcomctl32`: Links the Windows Common Controls library required for the Tree-View panel.

## Customizing Commands

All commands and folder structures are defined at the top of `main.cpp` and can be edited without touching any UI code.

### 1. Add or Edit Commands
Add a new entry to the `tools` vector with the display name, CLI command, and description:

```cpp
std::vector<ToolCommand> tools = {
    { "IP Config",      "ipconfig /all",       "Displays full TCP/IP network configuration." },
    { "Ping Localhost", "ping -n 4 127.0.0.1", "Tests local network stack response time." },
    { "Your Tool Name", "your command here",   "Description shown in the top-right panel." }
};
```

### 2. Organize Tree Folders
Add the tool's exact display name into any folder inside `treeLayout`:

```cpp
std::vector<TreeCategory> treeLayout = {
    { "Network", { "IP Config", "Ping Localhost" } },
    { "Custom",  { "Your Tool Name" } }
};
```
