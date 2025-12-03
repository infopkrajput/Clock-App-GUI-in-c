#include <windows.h>
#include <time.h>
#include <stdio.h>

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;

    case WM_TIMER:
        InvalidateRect(hwnd, NULL, TRUE); // redraw window
        return 0;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        // Get current time and date
        time_t now = time(NULL);
        struct tm *t = localtime(&now);

        char timeText[20];
        char dateText[40];
        char title[50];

        strftime(timeText, sizeof(timeText), "%H:%M:%S", t);
        strftime(dateText, sizeof(dateText), "%d %B %Y", t);

        // Set fonts
        HFONT hFontTime = CreateFont(
            48, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            ANSI_CHARSET, OUT_OUTLINE_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, VARIABLE_PITCH, TEXT("Segoe UI"));

        HFONT hFontDate = CreateFont(
            22, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            ANSI_CHARSET, OUT_OUTLINE_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, VARIABLE_PITCH, TEXT("Segoe UI"));

        // Draw Time (large)
        SelectObject(hdc, hFontTime);
        SetTextColor(hdc, RGB(255, 215, 0)); // Yellow
        SetBkMode(hdc, TRANSPARENT);
        TextOut(hdc, 100, 60, timeText, strlen(timeText));

        // Draw Date (small)
        SelectObject(hdc, hFontDate);
        SetTextColor(hdc, RGB(200, 200, 200)); // Light gray
        TextOut(hdc, 90, 130, dateText, strlen(dateText));

        // Title text
        HFONT hFontTitle = CreateFont(
            26, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            ANSI_CHARSET, OUT_OUTLINE_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, VARIABLE_PITCH, TEXT("Segoe UI"));
        SelectObject(hdc, hFontTitle);
        SetTextColor(hdc, RGB(255, 255, 255));
        TextOut(hdc, 80, 10, "Digital Clock", 13);

        // Cleanup
        DeleteObject(hFontTime);
        DeleteObject(hFontDate);
        DeleteObject(hFontTitle);

        EndPaint(hwnd, &ps);
    }
        return 0;
    }

    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    const char CLASS_NAME[] = "ClockWindow";

    WNDCLASS wc = {0};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClass(&wc);

    HWND hwnd = CreateWindow(
        CLASS_NAME,
        "Windows Clock (C)",
        WS_OVERLAPPEDWINDOW ^ WS_THICKFRAME, // lock resizing
        CW_USEDEFAULT, CW_USEDEFAULT,
        420, 260, // window size
        NULL, NULL, hInstance, NULL);

    ShowWindow(hwnd, nCmdShow);

    // Timer: Tick every 1000 ms (1 second)
    SetTimer(hwnd, 1, 1000, NULL);

    MSG msg = {0};
    while (GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}
