#include <Windows.h>
#include <gdiplus.h>

using namespace Gdiplus;

void DrawImageWithoutDPIScaling(Graphics *graphics, const WCHAR *filename) {
    // Load the image
    auto image = Image{filename};

    // Create a matrix to reset the DPI scaling (set it to 1:1 scaling)
    auto matrix = Matrix{};
    matrix.Scale(1.0f, 1.0f);

    // Apply the matrix to the graphics object
    graphics->SetTransform(&matrix);

    // Draw the image (this will use the non-scaled coordinates)
    graphics->DrawImage(&image, 0, 0);
}

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd) {
// int main() {

    // Initialize GDI+
    auto gdiplusStartupInput = GdiplusStartupInput{};
    auto gdiplusToken = ULONG_PTR{};
    // Initialize GDI+.
    GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);

    // Create a window and device context for drawing
    auto hwnd = GetConsoleWindow();
    auto hdc = GetDC(hwnd);

    auto graphics = Graphics{hdc};

    // Draw the image without DPI scaling
    DrawImageWithoutDPIScaling(&graphics, L"D:/OneDrive/Pictures/实用/crashmonitor.png");

    // Clean up and shut down GDI+
    ReleaseDC(hwnd, hdc);
    GdiplusShutdown(gdiplusToken);

    return 0;
}
