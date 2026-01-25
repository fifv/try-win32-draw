#include <cstdio>
#include <windows.h>
#include <gdiplus.h>
#include <windowsx.h>
// using namespace Gdiplus;
#pragma comment(lib, "Gdiplus.lib")

#include <dwmapi.h>
#pragma comment(lib, "dwmapi")


VOID OnPaint(HDC &hdc) {
    auto graphics = Gdiplus::Graphics(hdc);
    auto pen = Gdiplus::Pen(Gdiplus::Color(255, 0, 0, 255));
    graphics.DrawLine(&pen, 0, 0, 200, 100);
}

/**
 * ported from wails, just works
 * can do this before ShowWindow, which also happened eliminated the white flash
 */
auto centerWindow(HWND hWnd) -> void {
    const auto currentMonitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
    auto info = MONITORINFO{.cbSize = sizeof(MONITORINFO)};
    GetMonitorInfo(currentMonitor, &info);

    const auto workRect = info.rcWork;
    const auto screenMiddleW = workRect.left + (workRect.right - workRect.left) / 2;
    const auto screenMiddleH = workRect.top + (workRect.bottom - workRect.top) / 2;
    auto winRect = RECT{};
    GetWindowRect(hWnd, &winRect);
    const auto winWidth = winRect.right - winRect.left;
    const auto winHeight = winRect.bottom - winRect.top;
    const auto windowX = screenMiddleW - (winWidth / 2);
    const auto windowY = screenMiddleH - (winHeight / 2);
    SetWindowPos(hWnd, HWND_TOP, windowX, windowY, winWidth, winHeight, SWP_NOSIZE);
}

LRESULT CALLBACK WindowProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_CREATE: {
            {
                // printf("WM_CREATE\n");
                // /**
                //  * FINALLY SOMETHING WORKS!!!
                //  */
                // auto gwlIdx = GWL_EXSTYLE;
                // auto nStyle = ::GetWindowLongPtrW(hWnd, gwlIdx);
                // auto dwFlag = WS_EX_COMPOSITED;
                // if (const bool hasFlag = (nStyle & dwFlag) == dwFlag; true != hasFlag) {
                //     nStyle ^= dwFlag;
                //     ::SetWindowLongPtrW(hWnd, gwlIdx, nStyle);
                //     return TRUE;
                // }

                /**
                 * This in darkmodelib has effect, make the content not 'transparent for a while'
                 * But here no effect...?
                 *
                 * OHHH! If I set WS_EX_COMPOSITED on CreateWindowEx, this works!! and the above one seems unnecessary
                 *
                 * WTF, if WS_EX_COMPOSITED is not set, both CreateWindow and WM_CREATE, this SetWindowPos also works perfectly?!!
                 */
                ::SetWindowPos(hWnd, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);
            }
        } break;
        case WM_PAINT: {
            // // Sleep(1000);
            // auto ps = PAINTSTRUCT{};
            // auto hdc = BeginPaint(hWnd, &ps);
            // OnPaint(hdc);
            // EndPaint(hWnd, &ps);



            // {
            //     RECT rect;
            //     ::GetWindowRect(hWnd, &rect);
            //     ::MapWindowPoints(HWND_DESKTOP, hWnd, (LPPOINT)&rect, 2);
            //     ::OffsetRect(&rect, -rect.left, -rect.top);
            //     HDC hdc = ::GetWindowDC(hWnd);
            //     ::FillRect(hdc, &rect, (HBRUSH)CreateSolidBrush(RGB(100, 0, 0)));
            //     ::ReleaseDC(hWnd, hdc);
            // }

            // {
            //     RECT updateRect;
            //     HDC hdc;
            //     PAINTSTRUCT paintStruct;

            //     if (GetUpdateRect(hWnd, &updateRect, FALSE) &&
            //         (updateRect.left | updateRect.right | updateRect.top | updateRect.bottom)) {
            //         if (hdc = BeginPaint(hWnd, &paintStruct)) {
            //             updateRect = paintStruct.rcPaint;
            //             PhTnpCreateBufferedContext(Context, hdc);
            //             PhTnpPaint(hWnd, Context, Context->BufferedContext, &updateRect);
            //             BitBlt(
            //                 hdc, updateRect.left, updateRect.top, updateRect.right - updateRect.left,
            //                 updateRect.bottom - updateRect.top, Context->BufferedContext, updateRect.left, updateRect.top,
            //                 SRCCOPY
            //             );
            //             EndPaint(hWnd, &paintStruct);
            //         }
            //     }
            // }

            // {
            //     PAINTSTRUCT ps;
            //     HDC hdc = BeginPaint(hWnd, &ps);

            //     RECT rc;
            //     GetClientRect(hWnd, &rc);
            //     int width = rc.right - rc.left;
            //     int height = rc.bottom - rc.top;

            //     // 1. Create memory DC
            //     HDC memDC = CreateCompatibleDC(hdc);

            //     // 2. Create bitmap for back buffer
            //     HBITMAP memBmp = CreateCompatibleBitmap(hdc, width, height);
            //     HBITMAP oldBmp = (HBITMAP)SelectObject(memDC, memBmp);

            //     // 3. Fill background (blue)
            //     HBRUSH blueBrush = CreateSolidBrush(RGB(0, 0, 255));
            //     // FillRect(memDC, &rc, blueBrush);
            //     DeleteObject(blueBrush);

            //     // ---- draw other stuff here into memDC ----
            //     // TextOut, BitBlt, StretchBlt, etc.

            //     // 4. Blit to screen in ONE operation
            //     BitBlt(hdc, 0, 0, width, height, memDC, 0, 0, SRCCOPY);

            //     // 5. Cleanup
            //     SelectObject(memDC, oldBmp);
            //     DeleteObject(memBmp);
            //     DeleteDC(memDC);

            //     EndPaint(hWnd, &ps);
            // }
            // return 0;
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
        case WM_ERASEBKGND: {
            // Sleep(1000);
            // printf("WM_ERASEBKGND\n");
            // return 1;
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        default: {
            // Sleep(100);
            // printf("WindowProc: Unknown Message: 0x%X \n", message);
        }
    }
    return DefWindowProc(hWnd, message, wParam, lParam);
}

auto win32Init() -> void {
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    if (AttachConsole(ATTACH_PARENT_PROCESS)) {
        FILE *fp;
        freopen_s(&fp, "CONOUT$", "w", stdout);
    }
}
int wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPWSTR lpCmdLine, _In_ int nShowCmd) {
    win32Init();

    // Initialize GDI+.
    auto gdiplusStartupInput = Gdiplus::GdiplusStartupInput{};
    auto gdiplusToken = ULONG_PTR{};
    GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);

    // Step 1: Initialize Window Class
    auto wc = WNDCLASS{
        .style = CS_HREDRAW | CS_VREDRAW,

        .lpfnWndProc = WindowProc,
        .hInstance = GetModuleHandle(NULL),
        // .hbrBackground = NULL,
        // .hbrBackground = (HBRUSH)GetStockObject(BLACK_PEN),
        // .hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH),
        .hbrBackground = (HBRUSH)CreateSolidBrush(RGB(0, 0, 0)),
        // .hbrBackground = CreateSolidBrush(RGB(0, 0, 255)),

        .lpszClassName = L"RawImageWindowf",
    };
    RegisterClass(&wc);

    // Step 2: Create the Window
    auto hwnd = CreateWindowEx(
        /**
         * !!!!!!!!!!!!!!! THIS !!!!!!!!!!!!!!!!!!
         */
        // WS_EX_COMPOSITED,  // Extended styles
        0,                 // Extended styles
        wc.lpszClassName,  // Window class name
        L"Raw RGBA Image", // Window title
        // WS_POPUP,          // Window style
        // WS_POPUPWINDOW,          // Window style
        WS_OVERLAPPEDWINDOW, // Window style
        CW_USEDEFAULT, 0,    // Position
        1600, 900,           // Size (width, height)
        NULL,                // Parent window
        NULL,                // Menu
        wc.hInstance,        // Instance handle
        NULL                 // Additional parameters
    );

    if (hwnd == NULL) {
        return 0;
    }

    // SetLayeredWindowAttributes(hwnd, RGB(255, 0, 0), 0, LWA_COLORKEY);

    // This makes all pixels that are pure blue (0, 0, 255) transparent
    // SetLayeredWindowAttributes(hwnd, RGB(0, 0, 255), 0, LWA_COLORKEY);
    {
        auto dwmValue = BOOL{TRUE};
        ::DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dwmValue, sizeof(dwmValue));
        // auto margins = MARGINS{-100, -100, -100, -100};
        // ::DwmExtendFrameIntoClientArea(hwnd, &margins);

        BOOL cloak = TRUE;
        // ::DwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &cloak, sizeof(cloak));

        auto aa = DWMSBT_TABBEDWINDOW;
        // ::DwmSetWindowAttribute(hwnd, DWMWA_SYSTEMBACKDROP_TYPE, &aa, sizeof(aa));

        DWM_BLURBEHIND bb = {
            // Enable Blur Behind and apply to the entire client area
            .dwFlags = DWM_BB_ENABLE,
            .fEnable = true,
            .hRgnBlur = NULL,
        };
        // Apply Blur Behind
        //  DwmEnableBlurBehindWindow(hwnd, &bb);
    }


    // Step 3: Create a Memory Device Context and DIB Section
    // auto hdcWindow = GetDC(hwnd);

    // // Define the image size (let's assume 800x600 for this example)
    // auto width = 800;
    // auto height = 600;

    // // Create a DIB section for raw RGBA data (32bpp, 4 bytes per pixel)
    // auto bmi = BITMAPINFO{
    //     .bmiHeader = {
    //         .biSize = sizeof(BITMAPINFOHEADER),
    //         .biWidth = width,
    //         .biHeight = -height, // Negative height to get top-down bitmap
    //         .biPlanes = 1,
    //         .biBitCount = 32, // 32bpp for RGBA
    //         .biCompression = BI_RGB,
    //     }
    // };

    // void *pBits = NULL;
    // HBITMAP hBitmap = CreateDIBSection(hdcWindow, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0);


    // // Step 4: Create a Device Context for drawing
    // auto hdcMem = CreateCompatibleDC(hdcWindow);
    // SelectObject(hdcMem, hBitmap);

    // printf("1\n");
    // // Step 5: Draw the Bitmap to the Window using BitBlt
    // BitBlt(hdcWindow, 0, 0, width, height, hdcMem, 0, 0, SRCCOPY);
    // printf("2\n");

    // // Release resources
    // ReleaseDC(hwnd, hdcWindow);
    // DeleteDC(hdcMem);



    // Step 6: Show the Window
    // Sleep(1000);
    // printf("ShowWindow\n");
    // ShowWindow(hwnd, SW_SHOW);
    // ShowWindow(hwnd, SW_HIDE);
    // Sleep(1000);




    // Sleep(1000);
    // printf("UpdateWindow\n");
    // InvalidateRect(hwnd, NULL, FALSE);
    centerWindow(hwnd);
    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);
    {
        // BOOL cloak = FALSE;
        // ::DwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &cloak, sizeof(cloak));
    }



    // {
    //     RECT rect;
    //     ::GetWindowRect(hwnd, &rect);
    //     ::MapWindowPoints(HWND_DESKTOP, hwnd, (LPPOINT)&rect, 2);
    //     ::OffsetRect(&rect, -rect.left, -rect.top);
    //     HDC hdc = ::GetWindowDC(hwnd);
    //     ::FillRect(hdc, &rect, (HBRUSH)CreateSolidBrush(RGB(100, 0, 0)));
    //     ::ReleaseDC(hwnd, hdc);
    // }

    // Step 7: Run the Message Loop
    auto msg = MSG{};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}
