# Architecture
`user input -> app state update -> file service -> draw`

| Part | Job |
|---|---|
| UI | Draw the window and send user actions |
| State | Current folder, history, selection, sort, filter |
| File service | All filesystem access |
| Windows layer | Drives, open file, Recycle Bin |

- Keep state logic testable without a window.
- Keep Windows-specific and FFI code in one place.
- Large folders must not freeze the window.
