#include <cstdio>
#include <windows.h>
#include <gdiplus.h>
// using namespace Gdiplus;
#pragma comment(lib, "Gdiplus.lib")

#include <dwmapi.h>
#pragma comment(lib, "dwmapi")


VOID OnPaint(HDC &hdc) {
    auto graphics = Gdiplus::Graphics(hdc);
    auto pen = Gdiplus::Pen(Gdiplus::Color(255, 0, 0, 255));
    graphics.DrawLine(&pen, 0, 0, 200, 100);
}

LRESULT CALLBACK WindowProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_PAINT: {
            auto ps = PAINTSTRUCT{};
            auto hdc = BeginPaint(hWnd, &ps);
            OnPaint(hdc);
            EndPaint(hWnd, &ps);
            return 0;
        }
        case WM_ERASEBKGND: {
            // Sleep(1000);
            printf("WM_ERASEBKGND\n");
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(hWnd, message, wParam, lParam);
}

int main() {
    // Initialize GDI+.
    auto gdiplusStartupInput = Gdiplus::GdiplusStartupInput{};
    auto gdiplusToken = ULONG_PTR{};
    GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);

    // Step 1: Initialize Window Class
    auto wc = WNDCLASS{
        .style = CS_HREDRAW | CS_VREDRAW,

        .lpfnWndProc = WindowProc,
        .hInstance = GetModuleHandle(NULL),
        // .hbrBackground = (HBRUSH)GetStockObject(BLACK_PEN),
        .hbrBackground = (HBRUSH)CreateSolidBrush(RGB(0, 0, 0)),

        .lpszClassName = L"RawImageWindow",
    };
    RegisterClass(&wc);

    // Step 2: Create the Window
    auto hwnd = CreateWindowEx(
        0,                 // Extended styles
        wc.lpszClassName,  // Window class name
        L"Raw RGBA Image", // Window title
        WS_POPUP,          // Window style
        // WS_POPUPWINDOW,          // Window style
        // WS_OVERLAPPEDWINDOW,          // Window style
        CW_USEDEFAULT, CW_USEDEFAULT, // Position
        800, 600,                     // Size (width, height)
        NULL,                         // Parent window
        NULL,                         // Menu
        wc.hInstance,                 // Instance handle
        NULL                          // Additional parameters
    );

    if (hwnd == NULL) {
        return 0;
    }

    // Step 3: Create a Memory Device Context and DIB Section
    auto hdcWindow = GetDC(hwnd);

    // Define the image size (let's assume 800x600 for this example)
    auto width = 800;
    auto height = 600;

    // Create a DIB section for raw RGBA data (32bpp, 4 bytes per pixel)
    auto bmi = BITMAPINFO{
        .bmiHeader = {
            .biSize = sizeof(BITMAPINFOHEADER),
            .biWidth = width,
            .biHeight = -height, // Negative height to get top-down bitmap
            .biPlanes = 1,
            .biBitCount = 32, // 32bpp for RGBA
            .biCompression = BI_RGB,
        }
    };

    void *pBits = NULL;
    HBITMAP hBitmap = CreateDIBSection(hdcWindow, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0);

    // Set the raw RGBA data (example data)
    auto rawData = (unsigned char *)pBits;
    for (auto i = 0; i < width * height; i++) {
        // Example: red color
        rawData[i * 4 + 0] = 255; // Blue
        rawData[i * 4 + 1] = 0;   // Green
        rawData[i * 4 + 2] = 0;   // Red
        rawData[i * 4 + 3] = 255; // Alpha (fully opaque)
    }

    // Step 4: Create a Device Context for drawing
    auto hdcMem = CreateCompatibleDC(hdcWindow);
    SelectObject(hdcMem, hBitmap);

    printf("1\n");
    // Step 5: Draw the Bitmap to the Window using BitBlt
    BitBlt(hdcWindow, 0, 0, width, height, hdcMem, 0, 0, SRCCOPY);
    printf("2\n");

    // Release resources
    ReleaseDC(hwnd, hdcWindow);
    DeleteDC(hdcMem);


    {
        auto dwmValue = BOOL{TRUE};
        ::DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dwmValue, sizeof(dwmValue));
        // auto margins = MARGINS{-100, -100, -100, -100};
        // ::DwmExtendFrameIntoClientArea(hwnd, &margins);

        BOOL cloak = TRUE;
        // ::DwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &cloak, sizeof(cloak));
    }

    // Step 6: Show the Window
    // Sleep(1000);
    printf("ShowWindow\n");
    ShowWindow(hwnd, SW_SHOW);

    {
        RECT rect;
        ::GetWindowRect(hwnd, &rect);
        ::MapWindowPoints(HWND_DESKTOP, hwnd, (LPPOINT)&rect, 2);
        ::OffsetRect(&rect, -rect.left, -rect.top);
        HDC hdc = ::GetWindowDC(hwnd);
        ::FillRect(hdc, &rect, (HBRUSH)CreateSolidBrush(RGB(100, 0, 0)));
        ::ReleaseDC(hwnd, hdc);
    }

    {
        BOOL cloak = FALSE;
        ::DwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &cloak, sizeof(cloak));
    }

    // Sleep(1000);
    printf("UpdateWindow\n");
    UpdateWindow(hwnd);

    // Step 7: Run the Message Loop
    auto msg = MSG{};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}
