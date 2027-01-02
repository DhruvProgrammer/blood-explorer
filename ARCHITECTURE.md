# Architecture

`user input -> app/state update -> file service/platform -> draw`

The app remains a Blood-native `pkg/ui` application. UI code stays in `main.blood`; pure state, path, selection, and operation planning stays in `state.blood` and `comfort.blood`; filesystem access stays in `file_service.blood`; Windows-specific behavior stays behind `win_platform.blood` and `win_shell.c`.

## Current modules

| Part | Job | File |
|---|---|---|
| UI | Window, ribbon/address/nav/content/status layout, controls, dialogs, input routing | `main.blood` |
| App state | Tabs, favorites, theme, clipboard, prompts, confirmations | `main.blood`, `comfort.blood` |
| Folder state | Listing, history, selection, sorting, filtering, metadata, V2 operation state | `state.blood` |
| File service | Filesystem listing/metadata, safe copy/move/delete helpers, path-independent file logic | `file_service.blood` |
| Windows platform | Drives, shell open, Recycle Bin, Win32/COM FFI declarations | `win_platform.blood` |
| Windows C shim | Win32/Shell calls and future COM implementations | `win_shell.c` |
| Theme | Windows 10 colors, metrics, and shared style constants | `theme.blood` |
| Tests | State, path, sorting, filtering, safety, tabs, favorites, themes | `state_tests.blood`, `comfort_tests.blood` |

## Windows 10 target modules

New modules should be added only when a boundary or testability need is clear.

| Target module | Responsibility | Windows API / boundary |
|---|---|---|
| `enumeration` | Async/chunked listing, metadata, attributes, links, long/Unicode paths | `FindFirstFileExW`, `IShellFolder` |
| `file operations` | Safe copy/move/rename/delete, conflicts, progress, cancel, undo, elevation | `IFileOperation` plus Blood `std.sys.Fs` fallback |
| `icons` | Runtime Shell icons, overlays, thumbnails, type/path cache | `SHGetFileInfoW`, `IShellItemImageFactory` |
| `known places` | User folders, drives, capacity, libraries, network, cloud roots | `SHGetKnownFolderPath`, `GetDiskFreeSpaceExW` |
| `quick access` | Frequent folders, recent files, pins/unpins | Windows Quick access Shell folder |
| `watcher` | Live directory and drive/device refresh | `ReadDirectoryChangesW`, `WM_DEVICECHANGE` |
| `search` | Cancellable recursive search, later Windows Search index | `ISearchFolderItemFactory` |
| `shell integration` | Context verbs, Open with, Share, Properties, ZIP, shortcuts | `IContextMenu`, `ShellExecuteExW` |
| `recycle bin` | Recycle status, list, restore, empty, delete warning | Shell namespace / `IFileOperation` |
| `clipboard and drag` | `CF_HDROP` clipboard and OLE drag/drop | Win32 clipboard/OLE APIs |
| `settings` | Versioned per-user configuration and per-folder view state | `%APPDATA%` JSON/TOML/binary file |

## Safety and threading rules

- Keep state logic free of window handles and direct FFI so it can run under `std.sys.MemFs`.
- All Win32/COM calls belong in the C shim or a narrowly scoped Blood platform service.
- Never truncate UTF-16 paths into a shorter buffer and then act on them.
- Never delete a pre-existing destination tree during copy retry/rollback.
- Copy bytes to a temporary path first, then rename/replace the destination.
- Long-running work must carry a request/generation ID so stale results cannot replace the current folder.
- The M1 spikes must prove progress, cancellation, image upload, popup positioning, window-handle access, and OLE/clipboard support before the corresponding UI is treated as done.
- State tests use `MemFs` or temporary directories only; automated tests must not operate on real user documents.
