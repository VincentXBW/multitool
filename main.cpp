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

struct TreeCategory {
    std::string folderName;
    std::vector<std::string> toolNames;
};

std::vector<ToolCommand> tools = {
    { "IP Config",      "ipconfig /all",       "Displays full TCP/IP network configuration." },
    { "Ping Localhost", "ping -n 4 127.0.0.1", "Tests local network stack response time." },
    { "System Info",    "systeminfo",          "Displays detailed OS and hardware specs." },
    { "Flush DNS",      "ipconfig /flushdns",  "Clears the local DNS resolver cache." }
};

std::vector<TreeCategory> treeLayout = {
    { "Network", { "IP Config", "Ping Localhost", "Flush DNS" } },
    { "System",  { "System Info" } }
};

#define WM_APPEND_TEXT   (WM_USER + 1)
#define IDC_TREE         201
#define IDC_BTN_RUN      202
#define IDC_BTN_ADMIN    203
#define IDC_BTN_SEPARATE 204

HWND hTerminal = NULL;
HBRUSH hWhiteBrush = NULL;
HWND hTree = NULL, hTitle = NULL, hDesc = NULL;
HWND hBtnRun = NULL, hBtnAdmin = NULL, hBtnSeparate = NULL;
int selectedToolIndex = -1;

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

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE: {
            INITCOMMONCONTROLSEX icex = { sizeof(INITCOMMONCONTROLSEX), ICC_TREEVIEW_CLASSES };
            InitCommonControlsEx(&icex);

            hTree = CreateWindowExA(0, WC_TREEVIEWA, "",
                WS_CHILD | WS_VISIBLE | WS_BORDER | TVS_HASLINES | TVS_HASBUTTONS | TVS_LINESATROOT,
                10, 10, 350, 540, hwnd, (HMENU)IDC_TREE, NULL, NULL);

            hTitle = CreateWindowExA(0, "STATIC", "Select a command",
                WS_CHILD | WS_VISIBLE, 380, 15, 390, 25, hwnd, NULL, NULL, NULL);

            hDesc = CreateWindowExA(0, "STATIC", "Click an item in the tree on the left to view details.",
                WS_CHILD | WS_VISIBLE, 380, 45, 390, 60, hwnd, NULL, NULL, NULL);

            hBtnRun = CreateWindowExA(0, "BUTTON", "Run",
                WS_CHILD | WS_VISIBLE | WS_DISABLED, 380, 120, 90, 30, hwnd, (HMENU)IDC_BTN_RUN, NULL, NULL);

            hBtnAdmin = CreateWindowExA(0, "BUTTON", "Run as Admin",
                WS_CHILD | WS_VISIBLE | WS_DISABLED, 480, 120, 110, 30, hwnd, (HMENU)IDC_BTN_ADMIN, NULL, NULL);

            hBtnSeparate = CreateWindowExA(0, "BUTTON", "Separate CMD",
                WS_CHILD | WS_VISIBLE | WS_DISABLED, 600, 120, 120, 30, hwnd, (HMENU)IDC_BTN_SEPARATE, NULL, NULL);

            hTerminal = CreateWindowExA(
                0, "EDIT", "",
                WS_CHILD | WS_VISIBLE | WS_BORDER | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY,
                380, 280, 390, 270, hwnd, NULL, NULL, NULL
            );

            HFONT hFont = CreateFontA(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, ANSI_CHARSET,
                OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, FIXED_PITCH | FF_MODERN, "Consolas");
            SendMessageA(hTerminal, WM_SETFONT, (WPARAM)hFont, TRUE);

            hWhiteBrush = CreateSolidBrush(RGB(255, 255, 255));

            TVINSERTSTRUCTA tvis = {};
            tvis.hInsertAfter = TVI_LAST;
            tvis.item.mask = TVIF_TEXT | TVIF_PARAM;

            for (const auto& category : treeLayout) {
                tvis.hParent = TVI_ROOT;
                tvis.item.lParam = -1;
                tvis.item.pszText = (LPSTR)category.folderName.c_str();
                HTREEITEM hFolder = (HTREEITEM)SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&tvis);

                for (const auto& toolName : category.toolNames) {
                    int idx = FindToolIndex(toolName);
                    if (idx != -1) {
                        tvis.hParent = hFolder;
                        tvis.item.lParam = idx;
                        tvis.item.pszText = (LPSTR)tools[idx].name.c_str();
                        SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&tvis);
                    }
                }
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
            if (selectedToolIndex >= 0) {
                std::string cmd = tools[selectedToolIndex].cmd;
                switch (LOWORD(wParam)) {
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
            if ((HWND)lParam == hTerminal) {
                HDC hdc = (HDC)wParam;
                SetTextColor(hdc, RGB(0, 0, 0));
                SetBkColor(hdc, RGB(255, 255, 255));
                return (LRESULT)hWhiteBrush;
            }
            break;
        }

        case WM_DESTROY:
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

    HWND hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        "Multitool",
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
