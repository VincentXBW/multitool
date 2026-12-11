#include <windows.h>
#include <commctrl.h>
#include <string>
#include <vector>
#include <thread>

struct ToolCommand {
    std::string name;
    std::string cmd;
    std::string description;
};

struct TreeNode {
    std::string label;
    std::vector<TreeNode> children;
};

std::vector<ToolCommand> tools = {
    { "CTT WinUtil", "powershell -NoProfile -ExecutionPolicy Bypass -Command \"irm https://christitus.com | iex\"", "Launches Chris Titus Tech's Windows Utility (GUI tool, best run in Separate CMD)." },
    { "W11 Non-Admin Utils", "powershell -NoProfile -ExecutionPolicy Bypass -Command \"irm https://raw.githubusercontent.com/starchyunderscore/w11-nonadmin-utils/main/current/run.ps1 | iex\"", "Runs starchyunderscore's Windows 11 Non-Admin Utilities (MUST run non-admin in Separate CMD)." },
    { "Win11 Debloat (Raphire)", "powershell -NoProfile -ExecutionPolicy Bypass -Command \"& ([scriptblock]::Create((irm 'https://raphi.re'))) -RunDefaults\"", "Runs Raphire's Win11Debloat script with default debloat settings." },
    { "Sophia Script Wrapper", "powershell -NoProfile -ExecutionPolicy Bypass -Command \"irm https://sophia.plus | iex\"", "Downloads and launches the Sophia Script GUI wrapper for deep Windows tuning." },

    { "Command Prompt", "start cmd.exe", "Opens a new standard Windows Command Prompt window." },
    { "PowerShell", "start powershell.exe", "Opens a new Windows PowerShell window." },
    { "Windows Terminal", "start wt.exe", "Opens the modern Windows Terminal application." },
    { "MSYS2 UCRT64", "C:\\msys64\\msys2_shell.cmd -defterm -here -no-start -ucrt64", "Launches the MSYS2 UCRT64 shell environment (requires C:\\msys64)." },
    { "MSYS2 MINGW64", "C:\\msys64\\msys2_shell.cmd -defterm -here -no-start -mingw64", "Launches the MSYS2 MINGW64 shell environment (requires C:\\msys64)." },
    { "Calculator", "calc.exe", "Opens the Windows Calculator." },
    { "Notepad", "notepad.exe", "Opens Windows Notepad." },
    { "WordPad", "write.exe", "Opens WordPad rich text editor." },
    { "Paint", "mspaint.exe", "Opens Microsoft Paint." },
    { "Snipping Tool", "snippingtool.exe", "Opens the Windows Snipping Tool." },
    { "Steps Recorder", "psr.exe", "Opens Problem Steps Recorder to capture screenshots of user actions." },
    { "Character Map", "charmap.exe", "Opens Character Map to copy special Unicode symbols." },
    { "Magnifier", "magnify.exe", "Opens the Windows Screen Magnifier." },
    { "On-Screen Keyboard", "osk.exe", "Opens the Windows On-Screen Keyboard." },
    { "Remote Desktop", "mstsc.exe", "Opens the Remote Desktop Connection client." },
    { "Quick Assist", "quickassist.exe", "Opens Windows Quick Assist for remote screen sharing." },

    { "Control Panel", "control.exe", "Opens the classic Windows Control Panel." },
    { "Task Manager", "taskmgr.exe", "Opens Windows Task Manager." },
    { "Registry Editor", "regedit.exe", "Opens the Windows Registry Editor." },
    { "Device Manager", "devmgmt.msc", "Opens Device Manager to inspect hardware and drivers." },
    { "Disk Management", "diskmgmt.msc", "Opens Disk Management to partition and format drives." },
    { "Services Manager", "services.msc", "Opens Windows Services configuration." },
    { "Event Viewer", "eventvwr.msc", "Opens Event Viewer to inspect system and application logs." },
    { "Computer Management", "compmgmt.msc", "Opens the Computer Management console." },
    { "System Configuration", "msconfig.exe", "Opens MSConfig to manage startup and boot options." },
    { "System Information GUI", "msinfo32.exe", "Opens the graphical System Information viewer." },
    { "Resource Monitor", "resmon.exe", "Opens Resource Monitor for real-time CPU, disk, and network tracking." },
    { "Performance Monitor", "perfmon.exe", "Opens Windows Performance Monitor." },
    { "DirectX Diagnostic", "dxdiag.exe", "Opens the DirectX Diagnostic Tool for GPU, sound, and driver info." },
    { "Environment Variables", "rundll32.exe sysdm.cpl,EditEnvironmentVariables", "Opens the User and System Environment Variables editor." },
    { "Programs and Features", "appwiz.cpl", "Opens the classic Uninstall or Change a Program window." },
    { "Network Connections", "ncpa.cpl", "Opens Network Adapters and Connections." },
    { "Internet Options", "inetcpl.cpl", "Opens classic Internet Properties and proxy settings." },
    { "Sound Settings", "mmsys.cpl", "Opens the classic Sound playback and recording devices window." },
    { "Mouse Properties", "main.cpl", "Opens classic Mouse pointer and button properties." },
    { "Power Options", "powercfg.cpl", "Opens classic Power Options and sleep plan settings." },
    { "System Properties", "sysdm.cpl", "Opens System Properties (Computer Name, Hardware, Advanced)." },
    { "Windows Firewall", "firewall.cpl", "Opens Windows Defender Firewall settings." },
    { "System Restore", "rstrui.exe", "Opens the Windows System Restore wizard." },
    { "User Accounts (Netplwiz)", "netplwiz.exe", "Opens Advanced User Accounts management." },
    { "Certificate Manager (User)", "certmgr.msc", "Opens Current User Certificate Manager." },

    { "IP Config (Basic)", "ipconfig", "Displays basic IPv4, IPv6, and gateway information." },
    { "IP Config (All)", "ipconfig /all", "Displays full TCP/IP configuration, MAC addresses, and DNS servers." },
    { "Display DNS Cache", "ipconfig /displaydns", "Displays the contents of the local DNS resolver cache." },
    { "Flush DNS Cache", "ipconfig /flushdns", "Purges the local DNS resolver cache." },
    { "Ping Cloudflare (1.1.1.1)", "ping -n 4 1.1.1.1", "Pings Cloudflare DNS 4 times to check internet connectivity and latency." },
    { "Ping Google (8.8.8.8)", "ping -n 4 8.8.8.8", "Pings Google DNS 4 times to test external connectivity." },
    { "Ping Localhost", "ping -n 4 127.0.0.1", "Tests local loopback TCP/IP stack response." },
    { "Trace Route (1.1.1.1)", "tracert 1.1.1.1", "Traces the network hops to 1.1.1.1." },
    { "PathPing (1.1.1.1)", "pathping -n -q 10 1.1.1.1", "Combines ping and tracert to measure packet loss per hop." },
    { "DNS Lookup (Google)", "nslookup google.com", "Queries the default DNS server for google.com records." },
    { "Active Connections (Netstat)", "netstat -ano", "Lists all active TCP/UDP connections, listening ports, and owning PIDs." },
    { "Routing Table", "route print", "Displays the local IPv4 and IPv6 network routing tables." },
    { "ARP Cache", "arp -a", "Displays the local Address Resolution Protocol (IP-to-MAC) table." },
    { "Wi-Fi Saved Profiles", "netsh wlan show profiles", "Lists all saved Wi-Fi networks on this machine." },
    { "Wi-Fi Signal & Interface", "netsh wlan show interfaces", "Shows current Wi-Fi SSID, signal strength, radio type, and channel." },
    { "Public IP Address", "curl -s ifconfig.me", "Fetches your current external public IP address." },

    { "System Info (CLI)", "systeminfo", "Prints detailed OS version, uptime, hotfixes, and hardware specs." },
    { "OS Version", "ver", "Displays the exact Windows build version string." },
    { "Current User & Privileges", "whoami /all", "Displays current username, SID, groups, and security privileges." },
    { "Hostname", "hostname", "Prints the computer's network name." },
    { "Running Processes", "tasklist", "Lists all currently running processes and their memory usage." },
    { "Running Services", "net start", "Lists all currently running Windows services." },
    { "Installed Drivers", "driverquery", "Lists all installed device drivers and their types." },
    { "Environment Variables CLI", "set", "Prints all active environment variables and their values." },
    { "PATH Variable Entries", "powershell -NoProfile -Command \"$env:PATH -split ';'\"", "Prints every directory in your PATH on a separate line." },
    { "Installed WinGet Apps", "winget list", "Lists all installed applications detected by WinGet." },
    { "Search WinGet Updates", "winget upgrade", "Checks which installed apps have updates available via WinGet." },
    { "Installed Windows Updates", "wmic qfe list brief", "Lists installed Windows Quick Fix Engineering (KB) updates." },
    { "Startup Programs", "wmic startup get caption,command", "Lists programs configured to run automatically on login." },

    { "List Drives & Space", "wmic logicaldisk get name,volumename,filesystem,size,freespace", "Shows all drives, file systems, total capacity, and free space." },
    { "Disk Health (SMART)", "wmic diskdrive get model,status,interfacetype,size", "Checks physical drive models and SMART health status." },
    { "Check Disk (Read-Only)", "chkdsk C:", "Scans C: drive for file system errors without making changes." },
    { "Clean User Temp Files", "del /q /f /s %TEMP%\\*", "Deletes temporary files in the current user's TEMP folder." },
    { "Open Disk Cleanup", "cleanmgr.exe", "Launches the Windows Disk Cleanup utility." },
    { "Directory Tree", "tree", "Displays a graphical ASCII folder tree of the current directory." },

    { "Power Schemes", "powercfg /list", "Lists all available Windows power plans and marks the active one." },
    { "Battery Report", "powercfg /batteryreport /output \"%USERPROFILE%\\Desktop\\battery-report.html\" && echo Saved to Desktop!", "Generates a detailed HTML battery health report on your Desktop." },
    { "Sleep States Available", "powercfg /a", "Lists the sleep states (S0, S3, Hibernate) supported by this hardware." },
    { "Restart Explorer", "taskkill /f /im explorer.exe && start explorer.exe", "Restarts the Windows taskbar, desktop, and File Explorer shell." },
    { "Lock Workstation", "rundll32.exe user32.dll,LockWorkStation", "Immediately locks your Windows session." },
    { "Restart PC (10s)", "shutdown /r /t 10", "Restarts the computer in 10 seconds." },
    { "Shutdown PC (10s)", "shutdown /s /t 10", "Shuts down the computer in 10 seconds." },
    { "Abort Shutdown", "shutdown /a", "Cancels any pending scheduled shutdown or restart." },
    { "SFC Scannow", "sfc /scannow", "[ADMIN] Scans and repairs corrupted Windows system files." },
    { "DISM CheckHealth", "DISM /Online /Cleanup-Image /CheckHealth", "[ADMIN] Quickly checks if the Windows image has been flagged as corrupted." },
    { "DISM ScanHealth", "DISM /Online /Cleanup-Image /ScanHealth", "[ADMIN] Performs an advanced scan of the Windows component store." },
    { "DISM RestoreHealth", "DISM /Online /Cleanup-Image /RestoreHealth", "[ADMIN] Repairs the Windows component store using Windows Update." },
    { "DISM Component Cleanup", "DISM /Online /Cleanup-Image /StartComponentCleanup", "[ADMIN] Cleans up superseded components to free disk space." },
    { "Release IP", "ipconfig /release", "[ADMIN] Releases the current DHCP IP address." },
    { "Renew IP", "ipconfig /renew", "[ADMIN] Requests a new IP address from the DHCP server." },
    { "Reset Winsock", "netsh winsock reset", "[ADMIN] Resets Winsock Catalog to a clean state (reboot recommended)." },
    { "Reset TCP/IP Stack", "netsh int ip reset", "[ADMIN] Resets TCP/IP stack parameters to default (reboot recommended)." },
    { "Disable Windows Firewall", "netsh advfirewall set allprofiles state off", "[ADMIN] Turns off Windows Defender Firewall for all profiles." },
    { "Enable Windows Firewall", "netsh advfirewall set allprofiles state on", "[ADMIN] Turns on Windows Defender Firewall for all profiles." },
    { "Group Policy Editor", "gpedit.msc", "[ADMIN] Opens Local Group Policy Editor (Pro/Enterprise/Education)." },
    { "Force Group Policy Update", "gpupdate /force", "[ADMIN] Immediately refreshes local and domain Group Policy settings." },
    { "Local Security Policy", "secpol.msc", "[ADMIN] Opens Local Security Policy management console." },
    { "Local Users & Groups", "lusrmgr.msc", "[ADMIN] Opens Local Users and Groups management console." },
    { "Task Scheduler", "taskschd.msc", "[ADMIN] Opens Windows Task Scheduler." },
    { "Windows Defender Scan (Quick)", "\"%ProgramFiles%\\Windows Defender\\MpCmdRun.exe\" -Scan -ScanType 1", "[ADMIN] Runs a Windows Defender Quick Scan from the CLI." },
    { "Energy Efficiency Report", "powercfg /energy /output \"%USERPROFILE%\\Desktop\\energy-report.html\" && echo Saved to Desktop!", "[ADMIN] Analyzes system energy efficiency for 60 seconds and saves to Desktop." },
    { "Disable Hibernation", "powercfg /hibernate off", "[ADMIN] Disables hibernation and deletes hiberfil.sys to save disk space." },
    { "Enable Hibernation", "powercfg /hibernate on", "[ADMIN] Re-enables Windows hibernation support." },
    { "Ultimate Performance Plan", "powercfg -duplicatescheme e9a42b02-d5df-448d-aa00-03f14749eb61", "[ADMIN] Unlocks the hidden Ultimate Performance power scheme." },
    { "Upgrade All WinGet Apps", "winget upgrade --all --accept-package-agreements --accept-source-agreements", "[ADMIN] Upgrades all eligible applications system-wide via WinGet." },
    { "Reboot to BIOS / UEFI", "shutdown /r /fw /t 5", "[ADMIN] Restarts the PC directly into UEFI/BIOS firmware settings in 5 seconds." },
    { "Reboot to Safe Mode Menu", "shutdown /r /o /t 5", "[ADMIN] Restarts into Windows Advanced Startup Options (Safe Mode / Recovery)." },
    { "Enable Built-in Admin", "net user administrator /active:yes", "[ADMIN] Enables the hidden built-in Windows Administrator account." },
    { "Disable Built-in Admin", "net user administrator /active:no", "[ADMIN] Disables the hidden built-in Windows Administrator account." },
    { "Clean System Temp Files", "del /q /f /s C:\\Windows\\Temp\\*", "[ADMIN] Deletes temporary files from C:\\Windows\\Temp." }
};

std::vector<TreeNode> treeLayout = {
    { "Utils", {
        { "Tweaks", {
            { "CTT WinUtil", {} },
            { "W11 Non-Admin Utils", {} },
            { "Win11 Debloat (Raphire)", {} },
            { "Sophia Script Wrapper", {} }
        }},
        { "Tools", {
            { "Shells & Terminals", {
                { "Command Prompt", {} },
                { "PowerShell", {} },
                { "Windows Terminal", {} },
                { "MSYS2 UCRT64", {} },
                { "MSYS2 MINGW64", {} }
            }},
            { "Built-in Apps", {
                { "Calculator", {} },
                { "Notepad", {} },
                { "WordPad", {} },
                { "Paint", {} },
                { "Snipping Tool", {} },
                { "Steps Recorder", {} },
                { "Character Map", {} },
                { "Magnifier", {} },
                { "On-Screen Keyboard", {} }
            }},
            { "Remote & Support", {
                { "Remote Desktop", {} },
                { "Quick Assist", {} }
            }}
        }},
        { "Windows Consoles", {
            { "General & Settings", {
                { "Control Panel", {} },
                { "System Properties", {} },
                { "Environment Variables", {} },
                { "Programs and Features", {} },
                { "User Accounts (Netplwiz)", {} },
                { "Certificate Manager (User)", {} }
            }},
            { "Hardware & Devices", {
                { "Device Manager", {} },
                { "Disk Management", {} },
                { "Sound Settings", {} },
                { "Mouse Properties", {} },
                { "Power Options", {} },
                { "DirectX Diagnostic", {} }
            }},
            { "Monitoring & Logs", {
                { "Task Manager", {} },
                { "Resource Monitor", {} },
                { "Performance Monitor", {} },
                { "Event Viewer", {} },
                { "System Information GUI", {} }
            }},
            { "System & Network", {
                { "Registry Editor", {} },
                { "Services Manager", {} },
                { "Computer Management", {} },
                { "System Configuration", {} },
                { "Network Connections", {} },
                { "Internet Options", {} },
                { "Windows Firewall", {} },
                { "System Restore", {} }
            }}
        }}
    }},
    { "Network", {
        { "Diagnostics", {
            { "IP Config (Basic)", {} },
            { "IP Config (All)", {} },
            { "Public IP Address", {} },
            { "Active Connections (Netstat)", {} },
            { "Routing Table", {} },
            { "ARP Cache", {} },
            { "Display DNS Cache", {} }
        }},
        { "Wi-Fi", {
            { "Wi-Fi Saved Profiles", {} },
            { "Wi-Fi Signal & Interface", {} }
        }},
        { "Connectivity Tests", {
            { "Ping Cloudflare (1.1.1.1)", {} },
            { "Ping Google (8.8.8.8)", {} },
            { "Ping Localhost", {} },
            { "Trace Route (1.1.1.1)", {} },
            { "PathPing (1.1.1.1)", {} },
            { "DNS Lookup (Google)", {} }
        }},
        { "Cache", {
            { "Flush DNS Cache", {} }
        }}
    }},
    { "System & Info", {
        { "Hardware & OS", {
            { "System Info (CLI)", {} },
            { "OS Version", {} },
            { "Hostname", {} },
            { "Current User & Privileges", {} },
            { "Environment Variables CLI", {} },
            { "PATH Variable Entries", {} }
        }},
        { "Processes & Drivers", {
            { "Running Processes", {} },
            { "Running Services", {} },
            { "Installed Drivers", {} },
            { "Startup Programs", {} },
            { "Installed Windows Updates", {} }
        }},
        { "Packages (WinGet)", {
            { "Installed WinGet Apps", {} },
            { "Search WinGet Updates", {} }
        }}
    }},
    { "Storage & Disk", {
        { "List Drives & Space", {} },
        { "Disk Health (SMART)", {} },
        { "Check Disk (Read-Only)", {} },
        { "Clean User Temp Files", {} },
        { "Open Disk Cleanup", {} },
        { "Directory Tree", {} }
    }},
    { "Power & Session", {
        { "Power & Battery", {
            { "Power Schemes", {} },
            { "Battery Report", {} },
            { "Sleep States Available", {} }
        }},
        { "Session Control", {
            { "Restart Explorer", {} },
            { "Lock Workstation", {} },
            { "Restart PC (10s)", {} },
            { "Shutdown PC (10s)", {} },
            { "Abort Shutdown", {} }
        }}
    }},
    { "Admin Tools", {
        { "System Repairs (SFC & DISM)", {
            { "SFC Scannow", {} },
            { "DISM CheckHealth", {} },
            { "DISM ScanHealth", {} },
            { "DISM RestoreHealth", {} },
            { "DISM Component Cleanup", {} }
        }},
        { "Network & Firewall", {
            { "Release IP", {} },
            { "Renew IP", {} },
            { "Reset Winsock", {} },
            { "Reset TCP/IP Stack", {} },
            { "Enable Windows Firewall", {} },
            { "Disable Windows Firewall", {} }
        }},
        { "Policy & Admin Consoles", {
            { "Group Policy Editor", {} },
            { "Force Group Policy Update", {} },
            { "Local Security Policy", {} },
            { "Local Users & Groups", {} },
            { "Task Scheduler", {} }
        }},
        { "Power & Boot", {
            { "Energy Efficiency Report", {} },
            { "Ultimate Performance Plan", {} },
            { "Disable Hibernation", {} },
            { "Enable Hibernation", {} },
            { "Reboot to BIOS / UEFI", {} },
            { "Reboot to Safe Mode Menu", {} }
        }},
        { "Maintenance & Accounts", {
            { "Windows Defender Scan (Quick)", {} },
            { "Upgrade All WinGet Apps", {} },
            { "Clean System Temp Files", {} },
            { "Enable Built-in Admin", {} },
            { "Disable Built-in Admin", {} }
        }}
    }}
};

#define WM_APPEND_TEXT        (WM_USER + 1)
#define IDC_TREE              201
#define IDC_BTN_RUN           202
#define IDC_BTN_ADMIN         203
#define IDC_BTN_SEPARATE      204
#define IDC_BTN_RESTART_ADMIN 205

HWND hTerminal = NULL;
HBRUSH hWhiteBrush = NULL;
HFONT hUiFont = NULL;
HFONT hTermFont = NULL;
HWND hTree = NULL, hTitle = NULL, hDesc = NULL, hAdminBadge = NULL;
HWND hBtnRun = NULL, hBtnAdmin = NULL, hBtnSeparate = NULL, hBtnRestartAdmin = NULL;
int selectedToolIndex = -1;

void LayoutControls(HWND hwnd, int width, int height) {
    if (width <= 0 || height <= 0) return;

    const int margin = 10;
    const int gap = 10;
    const int minTreeW = 200;
    const int minRightW = 240;

    int treeW = (width * 42) / 100;
    if (treeW < minTreeW) treeW = minTreeW;
    if (width - treeW - gap - margin * 2 < minRightW) {
        treeW = width - minRightW - gap - margin * 2;
        if (treeW < 100) treeW = 100;
    }

    int treeH = height - margin * 2;
    if (treeH < 60) treeH = 60;

    int rightX = margin + treeW + gap;
    int rightW = width - rightX - margin;
    if (rightW < 80) rightW = 80;

    int topY = margin;
    int btnTopH = 26;
    int restartW = 140;
    if (restartW > rightW / 2) restartW = rightW / 2;
    int badgeW = rightW - restartW - gap;
    if (badgeW < 50) badgeW = 50;

    int titleY = topY + btnTopH + 12;
    int titleH = 25;
    int descY = titleY + titleH + 4;
    int descH = 56;
    int actY = descY + descH + 10;
    int actH = 30;

    int bGap = 8;
    int runW = 90;
    int adminW = 115;
    int sepW = 125;
    if (runW + adminW + sepW + bGap * 2 > rightW) {
        int each = (rightW - bGap * 2) / 3;
        if (each < 30) each = 30;
        runW = adminW = sepW = each;
    }

    int termY = actY + actH + 16;
    int termH = height - termY - margin;
    if (termH < 50) termH = 50;

    HDWP hdwp = BeginDeferWindowPos(9);
    if (hdwp) {
        hdwp = DeferWindowPos(hdwp, hTree, NULL, margin, margin, treeW, treeH, SWP_NOZORDER | SWP_NOACTIVATE);
        hdwp = DeferWindowPos(hdwp, hAdminBadge, NULL, rightX, topY + 2, badgeW, 22, SWP_NOZORDER | SWP_NOACTIVATE);
        hdwp = DeferWindowPos(hdwp, hBtnRestartAdmin, NULL, rightX + rightW - restartW, topY, restartW, btnTopH, SWP_NOZORDER | SWP_NOACTIVATE);
        hdwp = DeferWindowPos(hdwp, hTitle, NULL, rightX, titleY, rightW, titleH, SWP_NOZORDER | SWP_NOACTIVATE);
        hdwp = DeferWindowPos(hdwp, hDesc, NULL, rightX, descY, rightW, descH, SWP_NOZORDER | SWP_NOACTIVATE);
        hdwp = DeferWindowPos(hdwp, hBtnRun, NULL, rightX, actY, runW, actH, SWP_NOZORDER | SWP_NOACTIVATE);
        hdwp = DeferWindowPos(hdwp, hBtnAdmin, NULL, rightX + runW + bGap, actY, adminW, actH, SWP_NOZORDER | SWP_NOACTIVATE);
        hdwp = DeferWindowPos(hdwp, hBtnSeparate, NULL, rightX + runW + bGap + adminW + bGap, actY, sepW, actH, SWP_NOZORDER | SWP_NOACTIVATE);
        hdwp = DeferWindowPos(hdwp, hTerminal, NULL, rightX, termY, rightW, termH, SWP_NOZORDER | SWP_NOACTIVATE);
        EndDeferWindowPos(hdwp);
    }

    InvalidateRect(hwnd, NULL, TRUE);
}

bool IsRunningAsAdmin() {
    BOOL isAdmin = FALSE;
    PSID adminGroup = NULL;
    SID_IDENTIFIER_AUTHORITY ntAuthority = SECURITY_NT_AUTHORITY;
    if (AllocateAndInitializeSid(&ntAuthority, 2, SECURITY_BUILTIN_DOMAIN_RID,
        DOMAIN_ALIAS_RID_ADMINS, 0, 0, 0, 0, 0, 0, &adminGroup)) {
        CheckTokenMembership(NULL, adminGroup, &isAdmin);
        FreeSid(adminGroup);
    }
    return isAdmin != FALSE;
}

void RestartSelfAsAdmin(HWND hwnd) {
    char exePath[MAX_PATH];
    GetModuleFileNameA(NULL, exePath, MAX_PATH);
    HINSTANCE res = ShellExecuteA(hwnd, "runas", exePath, NULL, NULL, SW_SHOWNORMAL);
    if ((INT_PTR)res > 32) {
        PostQuitMessage(0);
    }
}

void RunCommand(HWND hwnd, const std::string& command) {
    SetWindowTextA(hTerminal, "");
    std::thread([hwnd, command]() {
        SECURITY_ATTRIBUTES sa = { sizeof(SECURITY_ATTRIBUTES), NULL, TRUE };
        HANDLE hReadPipe, hWritePipe;
        if (!CreatePipe(&hReadPipe, &hWritePipe, &sa, 0)) return;
        SetHandleInformation(hReadPipe, HANDLE_FLAG_INHERIT, 0);
        STARTUPINFOA si = { sizeof(STARTUPINFOA) };
        si.dwFlags = STARTF_USESHOWWINDOW | STARTF_USESTDHANDLES;
        si.wShowWindow = SW_HIDE;
        si.hStdOutput = hWritePipe;
        si.hStdError = hWritePipe;
        PROCESS_INFORMATION pi = { 0 };
        std::string fullCmd = "cmd.exe /c " + command;
        if (CreateProcessA(NULL, &fullCmd[0], NULL, NULL, TRUE, 0, NULL, NULL, &si, &pi)) {
            CloseHandle(hWritePipe);
            char buffer[256];
            DWORD bytesRead;
            while (ReadFile(hReadPipe, buffer, sizeof(buffer) - 1, &bytesRead, NULL) && bytesRead > 0) {
                buffer[bytesRead] = '\0';
                std::string* textChunk = new std::string(buffer);
                PostMessageA(hwnd, WM_APPEND_TEXT, 0, (LPARAM)textChunk);
            }
            CloseHandle(pi.hProcess);
            CloseHandle(pi.hThread);
        } else {
            CloseHandle(hWritePipe);
        }
        CloseHandle(hReadPipe);
    }).detach();
}

void RunAsAdmin(const std::string& command) {
    std::string params = "/c " + command + " & pause";
    ShellExecuteA(NULL, "runas", "cmd.exe", params.c_str(), NULL, SW_SHOW);
}

void RunInSeparateTerminal(const std::string& command) {
    std::string params = "/k " + command;
    ShellExecuteA(NULL, "open", "cmd.exe", params.c_str(), NULL, SW_SHOW);
}

int FindToolIndex(const std::string& name) {
    for (int i = 0; i < (int)tools.size(); i++) {
        if (tools[i].name == name) return i;
    }
    return -1;
}

void PopulateTree(HTREEITEM hParent, const std::vector<TreeNode>& nodes) {
    TVINSERTSTRUCTA tvis = {};
    tvis.hInsertAfter = TVI_LAST;
    tvis.item.mask = TVIF_TEXT | TVIF_PARAM;
    for (const auto& node : nodes) {
        int idx = node.children.empty() ? FindToolIndex(node.label) : -1;
        tvis.hParent = hParent;
        tvis.item.lParam = idx;
        tvis.item.pszText = (LPSTR)node.label.c_str();
        HTREEITEM hItem = (HTREEITEM)SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&tvis);
        if (!node.children.empty()) {
            PopulateTree(hItem, node.children);
        }
    }
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_CREATE: {
        INITCOMMONCONTROLSEX icex = { sizeof(INITCOMMONCONTROLSEX), ICC_TREEVIEW_CLASSES };
        InitCommonControlsEx(&icex);
        bool admin = IsRunningAsAdmin();
        hTree = CreateWindowExA(0, WC_TREEVIEWA, "",
            WS_CHILD | WS_VISIBLE | WS_BORDER | TVS_HASLINES | TVS_HASBUTTONS | TVS_LINESATROOT,
            10, 10, 350, 540, hwnd, (HMENU)IDC_TREE, NULL, NULL);
        hAdminBadge = CreateWindowExA(0, "STATIC",
            admin ? "Status: ADMINISTRATOR" : "Status: Standard User",
            WS_CHILD | WS_VISIBLE, 380, 12, 240, 22, hwnd, NULL, NULL, NULL);
        hBtnRestartAdmin = CreateWindowExA(0, "BUTTON",
            admin ? "Elevated" : "Restart as Admin",
            WS_CHILD | WS_VISIBLE | (admin ? WS_DISABLED : 0),
            630, 8, 140, 26, hwnd, (HMENU)IDC_BTN_RESTART_ADMIN, NULL, NULL);
        hTitle = CreateWindowExA(0, "STATIC", "Select a command",
            WS_CHILD | WS_VISIBLE, 380, 48, 390, 25, hwnd, NULL, NULL, NULL);
        hDesc = CreateWindowExA(0, "STATIC", "Click an item in the tree on the left to view details.",
            WS_CHILD | WS_VISIBLE, 380, 78, 390, 60, hwnd, NULL, NULL, NULL);
        hBtnRun = CreateWindowExA(0, "BUTTON", "Run",
            WS_CHILD | WS_VISIBLE | WS_DISABLED, 380, 150, 90, 30, hwnd, (HMENU)IDC_BTN_RUN, NULL, NULL);
        hBtnAdmin = CreateWindowExA(0, "BUTTON", "Run as Admin",
            WS_CHILD | WS_VISIBLE | WS_DISABLED, 480, 150, 110, 30, hwnd, (HMENU)IDC_BTN_ADMIN, NULL, NULL);
        hBtnSeparate = CreateWindowExA(0, "BUTTON", "Separate CMD",
            WS_CHILD | WS_VISIBLE | WS_DISABLED, 600, 150, 120, 30, hwnd, (HMENU)IDC_BTN_SEPARATE, NULL, NULL);
        hTerminal = CreateWindowExA(
            0, "EDIT", "",
            WS_CHILD | WS_VISIBLE | WS_BORDER | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY,
            380, 280, 390, 270, hwnd, NULL, NULL, NULL
        );
        hUiFont = CreateFontA(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, ANSI_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        hTermFont = CreateFontA(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, ANSI_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, FIXED_PITCH | FF_MODERN, "Consolas");
        HWND uiControls[] = { hAdminBadge, hBtnRestartAdmin, hTitle, hDesc, hBtnRun, hBtnAdmin, hBtnSeparate, hTree };
        for (HWND ctrl : uiControls) {
            SendMessageA(ctrl, WM_SETFONT, (WPARAM)hUiFont, TRUE);
        }
        SendMessageA(hTerminal, WM_SETFONT, (WPARAM)hTermFont, TRUE);
        hWhiteBrush = CreateSolidBrush(RGB(255, 255, 255));
        PopulateTree(TVI_ROOT, treeLayout);
        RECT rc;
        GetClientRect(hwnd, &rc);
        LayoutControls(hwnd, rc.right - rc.left, rc.bottom - rc.top);
        return 0;
    }
    case WM_GETMINMAXINFO: {
        MINMAXINFO* mmi = (MINMAXINFO*)lParam;
        mmi->ptMinTrackSize.x = 500;
        mmi->ptMinTrackSize.y = 340;
        return 0;
    }
    case WM_SIZE: {
        if (wParam != SIZE_MINIMIZED) {
            RECT rc;
            GetClientRect(hwnd, &rc);
            LayoutControls(hwnd, rc.right - rc.left, rc.bottom - rc.top);
        }
        return 0;
    }
    case WM_NOTIFY: {
        LPNMHDR nmhdr = (LPNMHDR)lParam;
        if (nmhdr->idFrom == IDC_TREE && nmhdr->code == TVN_SELCHANGED) {
            LPNMTREEVIEWA pnmtv = (LPNMTREEVIEWA)lParam;
            int idx = (int)pnmtv->itemNew.lParam;
            if (idx >= 0 && idx < (int)tools.size()) {
                selectedToolIndex = idx;
                SetWindowTextA(hTitle, tools[idx].name.c_str());
                SetWindowTextA(hDesc, tools[idx].description.c_str());
                EnableWindow(hBtnRun, TRUE);
                EnableWindow(hBtnAdmin, TRUE);
                EnableWindow(hBtnSeparate, TRUE);
            } else {
                selectedToolIndex = -1;
                SetWindowTextA(hTitle, "Category Folder");
                SetWindowTextA(hDesc, "Select a command inside this folder.");
                EnableWindow(hBtnRun, FALSE);
                EnableWindow(hBtnAdmin, FALSE);
                EnableWindow(hBtnSeparate, FALSE);
            }
        }
        return 0;
    }
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (id == IDC_BTN_RESTART_ADMIN) {
            RestartSelfAsAdmin(hwnd);
            return 0;
        }
        if (selectedToolIndex >= 0) {
            std::string cmd = tools[selectedToolIndex].cmd;
            switch (id) {
            case IDC_BTN_RUN:      RunCommand(hwnd, cmd); break;
            case IDC_BTN_ADMIN:    RunAsAdmin(cmd); break;
            case IDC_BTN_SEPARATE: RunInSeparateTerminal(cmd); break;
            }
        }
        return 0;
    }
    case WM_APPEND_TEXT: {
        std::string* textChunk = (std::string*)lParam;
        int len = GetWindowTextLengthA(hTerminal);
        SendMessageA(hTerminal, EM_SETSEL, (WPARAM)len, (LPARAM)len);
        SendMessageA(hTerminal, EM_REPLACESEL, FALSE, (LPARAM)textChunk->c_str());
        delete textChunk;
        return 0;
    }
    case WM_CTLCOLORSTATIC: {
        HWND target = (HWND)lParam;
        HDC hdc = (HDC)wParam;
        if (target == hTerminal) {
            SetTextColor(hdc, RGB(0, 0, 0));
            SetBkColor(hdc, RGB(255, 255, 255));
            return (LRESULT)hWhiteBrush;
        }
        if (target == hAdminBadge) {
            SetTextColor(hdc, IsRunningAsAdmin() ? RGB(0, 140, 0) : RGB(180, 90, 0));
            SetBkMode(hdc, TRANSPARENT);
            return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
        }
        break;
    }
    case WM_DESTROY:
        if (hUiFont) DeleteObject(hUiFont);
        if (hTermFont) DeleteObject(hTermFont);
        DeleteObject(hWhiteBrush);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    const char CLASS_NAME[] = "Window Class";
    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClass(&wc);
    std::string windowTitle = IsRunningAsAdmin() ? "Multitool [Administrator]" : "Multitool [Standard User]";
    HWND hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        windowTitle.c_str(),
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        800, 600,
        NULL, NULL, hInstance, NULL
    );
    if (hwnd == NULL) {
        return 0;
    }
    ShowWindow(hwnd, nCmdShow);
    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}
