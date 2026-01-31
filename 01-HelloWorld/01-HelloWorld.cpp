// 01-HelloWorld.cpp : Defines the entry point for the application.
//

#include "framework.h"
#include <string>
#include <cstring>
#include "01-HelloWorld.h"

#define MAX_LOADSTRING 100

// Global Variables:
HINSTANCE hInst;                                // current instance
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name

HWND hMainWindow;
HWND hLabel;
HWND hTextInput;
HWND hQuitButton;
HFONT hFont;

// TODO: Move to resource file?
const std::wstring prefix = L"Hello ";
const std::wstring suffix = L"!";

// Forward declarations of functions included in this code module:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);
VOID                InitializeWindow(HWND);
VOID                InitializeFont();
VOID                UpdateText();

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // Initialize global strings
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_MY01HELLOWORLD, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Perform application initialization:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_MY01HELLOWORLD));

    MSG msg;

    // Main message loop:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(hMainWindow, hAccelTable, &msg)
            && IsDialogMessage(hMainWindow, &msg) == 0)
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}



//
//  FUNCTION: MyRegisterClass()
//
//  PURPOSE: Registers the window class.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MY01HELLOWORLD));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_BTNFACE+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_MY01HELLOWORLD);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   FUNCTION: InitInstance(HINSTANCE, int)
//
//   PURPOSE: Saves instance handle and creates main window
//
//   COMMENTS:
//
//        In this function, we save the instance handle in a global variable and
//        create and display the main program window.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // Store instance handle in our global variable

   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
       CW_USEDEFAULT, 0, 335, 170, nullptr, nullptr, hInstance, nullptr);
   hMainWindow = hWnd;

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

//
//  FUNCTION: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  PURPOSE: Processes messages for the main window.
//
//  WM_COMMAND  - process the application menu
//  WM_PAINT    - Paint the main window
//  WM_DESTROY  - post a quit message and return
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
        {
            InitializeFont();
            InitializeWindow(hWnd);
        }
        break;
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // Parse the menu selections:
            switch (wmId)
            {
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            case IDC_EDIT:
                if (HIWORD(wParam) == EN_CHANGE) {
                    UpdateText();
                }
                break;
            case IDC_QUIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_DESTROY:
        DeleteObject(hFont);
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Message handler for about box.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}

VOID InitializeWindow(HWND hWnd)
{
    // Create controls
    // Label
    hLabel = CreateWindow(
        L"STATIC",
        L"", // Initial text
        WS_CHILD | WS_VISIBLE | SS_CENTER,
        10, 10, 300, 20, // x, y, width, height
        hWnd,
        (HMENU)IDC_LABEL,
        (HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE),
        NULL
    );
    
    // Text input
    hTextInput = CreateWindowEx(
        WS_EX_CLIENTEDGE,
        L"EDIT",
        L"World", // Default text
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
        10, 40, 300, 23,
        hWnd,
        (HMENU)IDC_EDIT,
        (HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE),
        NULL
    );

    // Quit button
    hQuitButton = CreateWindow(
        L"BUTTON",
        L"Quit",
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
        10, 75, 300, 23,
        hWnd,
        (HMENU)IDC_QUIT,
        (HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE),
        NULL
    );

    if (hFont)
    {
        SendMessage(hLabel, WM_SETFONT, (WPARAM)hFont, TRUE);
        SendMessage(hTextInput, WM_SETFONT, (WPARAM)hFont, TRUE);
        SendMessage(hQuitButton, WM_SETFONT, (WPARAM)hFont, TRUE);
    }

    UpdateText();
}

/*
 * Selects the UI font
 */
VOID InitializeFont() {
    if (hFont)
    {
        return;
    }

    // Get the system font
    NONCLIENTMETRICS ncm;
    ncm.cbSize = sizeof(NONCLIENTMETRICS);

    // Try to get system font metrics (works on Windows 95 and later)
    if (SystemParametersInfo(SPI_GETNONCLIENTMETRICS, sizeof(NONCLIENTMETRICS), &ncm, 0))
    {
        // Create font from system metrics (respects user's theme settings)
        hFont = CreateFontIndirect(&ncm.lfMessageFont);
    }
    else
    {
        // Fallback: Get the default GUI font
        LOGFONT lf;
        HFONT hStockFont = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
        if (hStockFont && GetObject(hStockFont, sizeof(LOGFONT), &lf))
        {
            // Create our own copy of the font so we can safely delete it later
            hFont = CreateFontIndirect(&lf);
        }
    }
}

VOID UpdateText() {
    int textLength = GetWindowTextLength(hTextInput);
    int bufferLength = textLength + prefix.length() + suffix.length() + 1;
    // Add 1 for the null terminator
    std::wstring displayText(bufferLength, L'\0');

    memcpy(&displayText[0], &prefix[0], prefix.length() * sizeof(WCHAR));

    GetWindowText(hTextInput, &displayText[prefix.length()], textLength + 1);

    memcpy(&displayText[bufferLength - suffix.length() - 1], &suffix[0], suffix.length() * sizeof(WCHAR));
    displayText[bufferLength - 1] = L'\0';
    SetWindowText(hLabel, displayText.c_str());
}
