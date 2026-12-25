#define WIN32_LEAN_AND_MEAN
#define UNICODE
#include <windows.h>

enum { ID_GREETING_LABEL = 100, ID_GREETING_BUTTON };

static LRESULT CALLBACK window_proc(HWND window, UINT message, WPARAM wparam,
                                    LPARAM lparam) {
  switch (message) {
  case WM_CREATE: {
    const CREATESTRUCTW *create = (const CREATESTRUCTW *)lparam;
    HWND label = CreateWindowW(L"STATIC", L"Click the button to show a greeting.",
                               WS_CHILD | WS_VISIBLE, 24, 20, 296, 20,
                               window, (HMENU)(INT_PTR)ID_GREETING_LABEL,
                               create->hInstance, NULL);
    HWND button = CreateWindowW(L"BUTTON", L"Show greeting",
                                WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON,
                                24, 50, 128, 30, window,
                                (HMENU)(INT_PTR)ID_GREETING_BUTTON,
                                create->hInstance, NULL);
    if (!label || !button) {
      return -1;
    }

    HFONT font = GetStockObject(DEFAULT_GUI_FONT);
    SendMessageW(label, WM_SETFONT, (WPARAM)font, FALSE);
    SendMessageW(button, WM_SETFONT, (WPARAM)font, FALSE);
    return 0;
  }
  case WM_SETFOCUS:
    SetFocus(GetDlgItem(window, ID_GREETING_BUTTON));
    return 0;
  case WM_COMMAND:
    // A native button sends BN_CLICKED to its parent window.
    if (LOWORD(wparam) == ID_GREETING_BUTTON && HIWORD(wparam) == BN_CLICKED) {
      SetDlgItemTextW(window, ID_GREETING_LABEL, L"Hello from Win32!");
      return 0;
    }
    break;
  case WM_DESTROY:
    PostQuitMessage(0);
    return 0;
  }
  return DefWindowProcW(window, message, wparam, lparam);
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE previous, PWSTR command_line,
                    int show_command) {
  (void)previous;
  (void)command_line;

  WNDCLASSW window_class = {0};
  window_class.lpfnWndProc = window_proc;
  window_class.hInstance = instance;
  window_class.hIcon = LoadIconW(NULL, IDI_APPLICATION);
  window_class.hCursor = LoadCursorW(NULL, IDC_ARROW);
  window_class.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
  window_class.lpszClassName = L"Win32CSample";
  if (!RegisterClassW(&window_class)) {
    MessageBoxW(NULL, L"Could not register the window class.",
                L"Win32 C Sample", MB_OK | MB_ICONERROR);
    return 1;
  }

  HWND window = CreateWindowW(window_class.lpszClassName, L"Win32 C Sample",
                              WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
                              CW_USEDEFAULT, CW_USEDEFAULT, 360, 140,
                              NULL, NULL, instance, NULL);
  if (!window) {
    MessageBoxW(NULL, L"Could not create the window.",
                L"Win32 C Sample", MB_OK | MB_ICONERROR);
    return 1;
  }
  ShowWindow(window, show_command);

  // GetMessage returns 0 on WM_QUIT and -1 on error.
  MSG message;
  BOOL result;
  while ((result = GetMessageW(&message, NULL, 0, 0)) > 0) {
    if (!IsDialogMessageW(window, &message)) {
      TranslateMessage(&message);
      DispatchMessageW(&message);
    }
  }
  return result == 0 ? (int)message.wParam : 1;
}
