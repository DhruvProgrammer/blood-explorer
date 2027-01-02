# Tasks

## Shipped baseline

- [x] Install Blood on Windows and pass `blood test`
- [x] Prove feasibility: open a window showing one folder's files
- [x] Navigation and history
- [x] Sorting, filtering, hidden files
- [x] Drives and opening files
- [x] Error handling and large folders; release version 1
- [x] Version 2 file operations
- [x] Version 3 comfort features
- [x] Windows 11-style visual checkpoint and v0.3.0 release

## Windows 10 parity pivot

The active target is Windows 10 File Explorer dark mode, using `docs/reference/win10-quick-access.png` as the visual reference. That reference image still needs to be supplied/saved before M2 visual sign-off. Work one milestone at a time; make one focused commit per slice; run `blood check`, `blood lint`, `blood test`, and `blood build blood_explorer.main -o blood-explorer.exe` after each code slice.

### M0 — Data safety

- [ ] M0.1 Add failing merge-copy test: copying a tree into an existing folder preserves pre-existing destination files and merges children.
- [ ] M0.2 Replace destructive copy retry: remove `cleanup_tree(dst)` from `copy_tree`; merge folders and clean only temporary/incomplete artifacts created by the operation.
- [ ] M0.3 Add failing atomic-file test: replacing a file writes a temporary path and renames it into place; failures leave the previous destination intact.
- [ ] M0.4 Make `copy_file`/`move_path` preserve sources until the new copy is complete; report cleanup failures instead of silently swallowing them where feasible.
- [ ] M0.5 Add path-capacity validation/test: refuse UTF-16 paths that do not fit the FFI buffer instead of truncating them.
- [ ] M0.6 Update the C recycle shim to avoid acting on truncated paths and add `FOF_WANTNUKEWARNING`; return a distinct result when permanent deletion warning/confirmation is required.
- [ ] M0.7 Update Blood recycle state/UI copy so unsupported Recycle Bin locations require explicit permanent-delete confirmation rather than silently deleting.
- [ ] M0.8 Run all checks/build and report exact output and unverified Windows Shell behavior.

### M1 — Feasibility spikes

- [ ] M1.1 Real Shell icon: `SHGetFileInfoW` or `IShellItemImageFactory` -> RGBA -> `View.image`/upload path; write findings to `docs/SPIKES.md`.
- [ ] M1.2 Click modifiers, double-click, and pointer-position popup/context menu.
- [ ] M1.3 Non-freezing long copy with progress and cancellation.
- [ ] M1.4 Custom title bar/Quick Access toolbar, or verified native-title-bar fallback.
- [ ] M1.5 OLE drag/drop with other applications using the window handle.
- [ ] M1.6 `CF_HDROP` clipboard interop with real Windows Explorer.

### M2 — Windows 10 window layout, colors, and real icons

- [ ] M2.1 Put all Windows 10 colors/metrics in `theme.blood` from the reference screenshot.
- [ ] M2.2 Build black title bar/Quick Access row or documented fallback.
- [ ] M2.3 Build ribbon tab row and collapsible ribbon body with File/Home/Share/View.
- [ ] M2.4 Build address/search row at the Windows 10 position.
- [ ] M2.5 Build 200 px navigation pane with 36 px rows and `#333333` selection.
- [ ] M2.6 Build content area, 39 px file-row pitch, and 35 px status bar.
- [ ] M2.7 Add real runtime icons without bundling Microsoft assets.
- [ ] M2.8 Capture side-by-side screenshots and record differences from the reference.

### M3 — Async listing, navigation tree, breadcrumbs, Quick access, This PC

- [ ] M3.1 Request-ID generation for folder listings so late results cannot replace the current folder.
- [ ] M3.2 Chunked/async enumeration; verify a 10,000-file folder stays responsive.
- [ ] M3.3 Lazy expandable navigation tree.
- [ ] M3.4 Breadcrumbs with per-segment dropdown and empty-space click-to-edit.
- [ ] M3.5 Path history dropdown and `%ENV_VAR%` expansion.
- [ ] M3.6 Quick access Frequent folders and Recent files groups/counts.
- [ ] M3.7 This PC folders, drives, capacity bars, and free-space text.
- [ ] M3.8 Live directory/device refresh.

### M4 — Selection, views, columns, sorting, grouping, keyboard

- [ ] M4.1 Multi-selection model with Ctrl/Shift click and keyboard ranges.
- [ ] M4.2 Check-box selection and box selection.
- [ ] M4.3 All eight Windows 10 views with state tests.
- [ ] M4.4 Column resize/reorder/show/hide and size-to-fit.
- [ ] M4.5 Group headers and group collapse.
- [ ] M4.6 Type-to-jump, inline rename, keyboard map, and focus states.
- [ ] M4.7 Faded cut/hidden items, tooltips, and empty/loading/denied states.

### M5 — File operations, dialogs, undo, clipboard, drag/drop

- [ ] M5.1 Per-file conflict queue: replace, skip, compare/cancel, apply-to-all where supported.
- [ ] M5.2 Progress dialog with speed, time left, pause/cancel if Blood supports safe cancellation.
- [ ] M5.3 Undo/redo for supported operations.
- [ ] M5.4 Native `CF_HDROP` clipboard and internal/external drag/drop.
- [ ] M5.5 Move/copy-to-folder commands and path-copy shortcut.
- [ ] M5.6 Round-trip tests against real Windows Explorer in temp directories.

### M6 — Ribbon and context menus

- [ ] M6.1 File tab commands and frequent places.
- [ ] M6.2 Home tab: Pin, Copy/Paste/Cut/Copy path, Move/Copy to, Delete, Rename, New item, Easy access, Properties, Select all/none/invert.
- [ ] M6.3 Share tab: share/email/ZIP/burn/print/fax/access commands with real or disabled states.
- [ ] M6.4 View tab: panes, view modes, sort/group, columns, check boxes, extensions, hidden items, options.
- [ ] M6.5 Contextual Drive/Picture/Music/Video/App/Compressed/Search tabs as state permits.
- [ ] M6.6 File/folder/drive/multi-select/empty-space/nav/column/Recycle Bin context menus with submenus and shortcuts.

### M7 — Search, Properties, Recycle Bin, panes, ZIP, shell extras

- [ ] M7.1 Cancellable recursive search and Windows Search/Shell index spike.
- [ ] M7.2 Properties dialog with General, Security, Details, and Previous Versions status.
- [ ] M7.3 Recycle Bin list/restore/empty.
- [ ] M7.4 Preview and Details panes.
- [ ] M7.5 ZIP compress/extract and Open with.
- [ ] M7.6 Shell context menu/verb integration or safe custom-menu fallback.

### M8 — Settings, DPI, accessibility, long-run, docs, release

- [ ] M8.1 Versioned `%APPDATA%` settings for window, views, columns, sort, panes, pins, and per-folder state.
- [ ] M8.2 DPI scaling and minimum-size/responsive behavior.
- [ ] M8.3 Accessibility audit and keyboard-only checklist.
- [ ] M8.4 Long-run/large-folder and failure-injection checks.
- [ ] M8.5 Update README/SPEC/docs with verified gaps and release notes.
- [ ] M8.6 Full check/lint/test/build, manual Windows checklist, screenshots, and release.
