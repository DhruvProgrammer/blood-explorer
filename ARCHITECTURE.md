# Architecture
`user input -> app state update -> file service -> draw`

| Part | Job |
|---|---|
| UI | Draw the window and send user actions (`main.blood`) |
| State | Current folder, history, selection, sort, filter and V2 operations (`state.blood`); tabs, favorites and theme (`comfort.blood`) |
| File service | All filesystem access (`file_service.blood`) |
| Windows layer | Drives, open file, Recycle Bin (`win_platform.blood`, `win_shell.c`) |

- Keep state logic testable without a window.
- Keep Windows-specific and FFI code in one place.
- Large folders must not freeze the window.
