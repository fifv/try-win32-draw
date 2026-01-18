#include <iostream>
// #include <windows.h>
#include <vector>
#include <dwmapi.h>

auto hWnds = std::vector<HWND>();


BOOL CALLBACK EnumWindowsCallback(HWND hWnd, LPARAM lParam) {
    BOOL isTopLevel = !(GetWindowLong(hWnd, GWL_STYLE) & WS_CHILD);
    if (isTopLevel) {


        // BOOL oldDwmValue;
        // ::DwmGetWindowAttribute(hWnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &oldDwmValue, sizeof(oldDwmValue));

        // if (oldDwmValue == 0) {
        //     BOOL dwmValue = TRUE;
        //     ::DwmSetWindowAttribute(hWnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dwmValue, sizeof(dwmValue));
        //     std::cout << hWnd << "  " << oldDwmValue << '\n';
        // }


        WCHAR moduleName[MAX_PATH] = {0};
        UINT len = GetWindowModuleFileNameW(hWnd, moduleName, MAX_PATH);
        std::wcout << len << " - " << moduleName << '\n';
    }

    return TRUE;
}
int main() {
    std::cout << "Hello, from TryDWM!\n";

    // EnumWindows(EnumWindowsCallback, NULL);
    std::cout << std::string("123").ends_with("3") << '\n';

    // WCHAR moduleName[MAX_PATH] = {0};
    // HWND hWnd = (HWND)0x5f04f4L;
    // UINT len = GetWindowModuleFileNameW(hWnd, moduleName, MAX_PATH);
    // std::wcout << len << " - " << moduleName << '\n';


    // BOOL dwmValue = TRUE;
    // ::DwmSetWindowAttribute((HWND)0x40d92, DWMWA_USE_IMMERSIVE_DARK_MODE, &dwmValue, sizeof(dwmValue));
    // std::cout << "GetWindowLongPtr " << GetWindowLongPtr((HWND)0x40d92, WS_VISIBLE) << '\n';
    WCHAR *a;
    a = new WCHAR(30);
    // std::wcout << "NULL String:" << std::wstring(NULL) << a << '\n';
    ;
}
