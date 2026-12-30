#include <windows.h>
#include <shellapi.h>
#include <stdint.h>

int bx_shell_open(const uint16_t *path) {
    if (!path) return 0;
    HINSTANCE r = ShellExecuteW(NULL, L"open", (LPCWSTR)path, NULL, NULL, SW_SHOWNORMAL);
    return ((INT_PTR)r > 32) ? 1 : 0;
}

int bx_recycle(const uint16_t *path) {
    wchar_t buf[1040];
    if (!path) return 0;
    size_t n = 0;
    while (path[n] && n < 1038) {
        buf[n] = (wchar_t)path[n];
        n++;
    }
    buf[n] = 0;
    buf[n + 1] = 0;
    SHFILEOPSTRUCTW op;
    ZeroMemory(&op, sizeof(op));
    op.hwnd = NULL;
    op.wFunc = FO_DELETE;
    op.pFrom = buf;
    op.fFlags = FOF_ALLOWUNDO | FOF_NOCONFIRMATION | FOF_SILENT | FOF_NOERRORUI;
    int rc = SHFileOperationW(&op);
    return (rc == 0 && !op.fAnyOperationsAborted) ? 1 : 0;
}

uint32_t bx_logical_drives(void) {
    return (uint32_t)GetLogicalDrives();
}

uint32_t bx_drive_type(uint32_t letter) {
    wchar_t root[4];
    root[0] = (wchar_t)(L'A' + (letter & 31u));
    root[1] = L':';
    root[2] = L'\\';
    root[3] = 0;
    return (uint32_t)GetDriveTypeW(root);
}
