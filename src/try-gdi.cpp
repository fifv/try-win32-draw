/**
 * https://learn.microsoft.com/en-us/windows/win32/gdiplus/-gdiplus-drawing-a-line-use
 */

#include <format>
#include <print>
#include <string>
#include <ranges>

#include <windows.h>
#include <objidl.h>
#include <gdiplus.h>
// #include <dwmapi.h>

using namespace Gdiplus;
#pragma comment(lib, "Gdiplus.lib")
// #pragma comment(lib, "dwmapi")

VOID OnPaint(HDC hdc) {
    auto graphics = Graphics{hdc};
    auto pen = Pen{Color(255, 0, 0, 255)};
    // for (auto const& i : std::views::iota(-3000L, 3000L)) {
    //     graphics.DrawLine(&pen, 0, i, 2000, 1000);
    // }
    // for (auto const &i : std::views::iota(0, 2560)) {
    //     graphics.DrawLine(&pen, (1790 - i), 0, (1790 - i), 1114);
    // }
    // for (auto const &x : std::views::iota(0, 1790)) {
    //     for (auto const &y : std::views::iota(0, 1114)) {
    //         graphics.DrawLine(&pen, x, y, x+1, y+1);
    //     }
    // }

    // auto image = Image{L"D:/OneDrive/Pictures/39164e63f6246b6020a8ec83edf81a4c500fa246.jpg"};
    // graphics.DrawImage(&image, 60, 10);
    auto image = Image{L"D:/OneDrive/Pictures/实用/crashmonitor.png"};
    // Create a matrix to reset the DPI scaling (set it to 1:1 scaling)
    auto matrix = Matrix{};
    matrix.Scale(1.0f, 1.0f);
    // Apply the matrix to the graphics object
    graphics.SetTransform(&matrix);
    graphics.DrawImage(&image, 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN));
    // for (auto const& i : std::views::iota(-10, 10)) {
    //     graphics.DrawImage(&image, 0, 0, GetSystemMetrics(SM_CXSCREEN) - i, GetSystemMetrics(SM_CYSCREEN) - 10);
    //     Sleep(500);
    // }
    // graphics.DrawImage(&image, 0, 0, 2560, 1600);
    // graphics.DrawImage(&image, 0, 0);
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_KEYDOWN: {
            if (wParam == VK_ESCAPE || true) {
                PostMessage(hWnd, WM_CLOSE, 0, 0); // Post a WM_CLOSE message to close the window
            }
            return 0;
        } break;
        case WM_CREATE: {
            // Sleep(1000);
            return 0;
        } break;
        case WM_PAINT: {
            auto ps = PAINTSTRUCT{};

            // auto hdc = GetDC(hWnd);
            // OnPaint(hdc);
            // ReleaseDC(hWnd, hdc);
            // Sleep(1000);

            auto hdc = BeginPaint(hWnd, &ps);
            OnPaint(hdc);
            EndPaint(hWnd, &ps);
                // PostMessage(hWnd, WM_CLOSE, 0, 0); // Post a WM_CLOSE message to close the window
            return 0;
        } break;
        case WM_DESTROY: {
            PostQuitMessage(0);
            return 0;
        } break;
        default: {
            return DefWindowProc(hWnd, message, wParam, lParam);
        } break;
    }
} // WndProc

void tryPrintOnWin32() {

    /* create a new console windows, not expected */
    // if (!AllocConsole()) {
    //     MessageBox(NULL, L"Failed to allocate console", L"Error", MB_OK);
    //     return 1;
    // }

    /* always return nullptr, doesn't work */
    auto consoleWnd = GetConsoleWindow();
    if (consoleWnd || false) {
        // Redirect stdout to the console
        FILE *fp;
        freopen_s(&fp, "CONOUT$", "w", stdout);

        // Now you can print to the console using printf
    }

    /* works */
    auto attachResult = AttachConsole(ATTACH_PARENT_PROCESS);
    if (attachResult) {
        FILE *fp;
        freopen_s(&fp, "CONOUT$", "w", stdout);
    }

    auto text = std::format("consoleWnd: {} attachResult: {}", (uint64_t)consoleWnd, attachResult);

    /* doesn't work at all */
    OutputDebugStringW(L"My output string.");
    printf("Hello, this is printed to the console!\n");

    // MessageBoxA(NULL, text.c_str(), "Win32 App", MB_OK);
}
INT WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, PSTR, INT iCmdShow) {
    tryPrintOnWin32();
    /**
     * THAT'S IT! WORKS!
     * If a win32 app doesn't declare as dpi-aware, dwm will scale it in propotion to DPI
     *
     * microsoft recommend use manifest, that just works with cmake
     */
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    std::println(
        "GetSystemMetrics(SM_CXSCREEN): {}, GetSystemMetrics(SM_CYSCREEN): {}", GetSystemMetrics(SM_CXSCREEN),
        GetSystemMetrics(SM_CYSCREEN)
    );

    auto gdiplusStartupInput = GdiplusStartupInput{};
    auto gdiplusToken = ULONG_PTR{};
    // Initialize GDI+.
    GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);


    auto wndClass = WNDCLASS{
        .style = CS_HREDRAW | CS_VREDRAW,
        .lpfnWndProc = WndProc,
        .cbClsExtra = 0,
        .cbWndExtra = 0,
        .hInstance = hInstance,
        .hIcon = LoadIcon(NULL, IDI_APPLICATION),
        .hCursor = LoadCursor(NULL, IDC_ARROW),
        .hbrBackground = 0,
        // .hbrBackground = (HBRUSH)GetStockObject(HOLLOW_BRUSH),
        .lpszMenuName = NULL,
        .lpszClassName = TEXT("GettingStarted"),
    };
    RegisterClass(&wndClass);



    auto hWnd = CreateWindowEx(
        WS_EX_APPWINDOW,               // Extended styles
        TEXT("GettingStarted"),        // window class name
        TEXT("Getting Started"),       // window caption
        WS_POPUP | WS_VISIBLE,         // window style
        0,                             // initial x position
        0,                             // initial y position
        GetSystemMetrics(SM_CXSCREEN), // Fullscreen width
        /**
         * why?? if i keep honeyview open in fullscreen, wrong thing will appear in the right bottom and bottom
         * but the height +1 fix that ???
         * all these styles below have not effect
         */
        GetSystemMetrics(SM_CYSCREEN), // Fullscreen height
        NULL,                          // parent window handle
        NULL,                          // window menu handle
        hInstance,                     // program instance handle
        NULL
    ); // creation parameters

    //     BOOL dwmValue = TRUE;
    // ::DwmSetWindowAttribute(hWnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dwmValue, sizeof(dwmValue));

    ShowWindow(hWnd, iCmdShow);
    UpdateWindow(hWnd);

    // SetWindowPos(
    //     hWnd, NULL, 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN),
    //     SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED
    // );
    // SetWindowLong(hWnd, GWL_STYLE, GetWindowLong(hWnd, GWL_STYLE) & ~(WS_CAPTION | WS_THICKFRAME));
    // SetWindowLong(
    //     hWnd, GWL_EXSTYLE,
    //     GetWindowLong(hWnd, GWL_EXSTYLE) & ~(WS_EX_DLGMODALFRAME | WS_EX_WINDOWEDGE | WS_EX_CLIENTEDGE | WS_EX_STATICEDGE)
    // );

    if (false) {
        HMONITOR hmon = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi = {sizeof(mi)};
        if (!GetMonitorInfo(hmon, &mi)) {
            return NULL;
        }
        CreateWindow(
            TEXT("GettingStarted"),                      /*  */
            TEXT("something interesting might go here"), /*  */
            WS_POPUP | WS_VISIBLE,                       /*  */
            mi.rcMonitor.left,                           /*  */
            mi.rcMonitor.top,                            /*  */
            mi.rcMonitor.right - mi.rcMonitor.left,      /*  */
            mi.rcMonitor.bottom - mi.rcMonitor.top,      /*  */
            hWnd,                                        /*  */
            NULL,                                        /*  */
            hInstance,                                   /*  */
            0                                            /*  */
        );

        std::println(
            "GetMonitorInfo width: {} height: {}", mi.rcMonitor.right - mi.rcMonitor.left, mi.rcMonitor.bottom - mi.rcMonitor.top
        );
    }

    /**
     * main loop
     */
    auto msg = MSG{};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    GdiplusShutdown(gdiplusToken);
    return msg.wParam;
} // WinMain
