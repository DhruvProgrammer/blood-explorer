# Tasks

## Shipped

- [x] Install Blood on Windows and pass `blood test`
- [x] Prove feasibility: open a window showing one folder's files. Report back before continuing
- [x] Navigation and history
- [x] Sorting, filtering, hidden files
- [x] Drives and opening files
- [x] Error handling and large folders; release version 1
- [x] Version 2 file operations
- [x] Version 3 comfort features

## Windows 11 File Explorer parity rebuild

Rules for this rebuild:

- Do one checkbox-sized slice at a time; keep each commit focused.
- Run `blood check`, `blood lint`, `blood test`, and `blood build` after every code slice.
- Add or update pure state tests before changing selection, tree, menu, breadcrumb, view-mode, or persistence logic.
- Test file operations only in temporary folders; never mutate the user's real files in automated tests.
- Verify Blood APIs with `blood guide` and the locked `ui`/`ui.app` package source before using them.
- Keep Win32/COM/FFI code in `win_platform.blood` and `win_shell.c`; keep layout and interaction state in Blood.
- Capture before/after screenshots for visible UI slices at 1280×800 and a maximized/1920-wide window.

### M0 — Baseline, tokens, and safety

- [x] M0.1 Verify file-icon support: the locked Blood Windows backend maps `IconKind.File` to a generic glyph, so ship typed Fluent glyph categories now; real shell icons/thumbnails remain M6.3.
- [x] M0.2 Capture baseline screenshots of the current app at default and wide widths; record clipping, spacing, and overflow defects in `docs/UI_PARITY.md`.
- [x] M0.3 Declare a minimum window size through `ui.app.WindowKind.Standard { min }` instead of the fixed-size shorthand.
- [ ] M0.4 Move remaining one-off colors, radii, fonts, and row metrics into `theme.blood`; keep dark and light palettes complete.
- [ ] M0.5 Add a small UI audit note/checklist in `docs/` describing reference windows, screenshot paths, and known Blood limitations.

### M1 — Title/tab strip, address bar, search, and command bar

- [ ] M1.1 Match Windows 11 tab-strip height, tab width, active/idle/hover fills, radius, close hit target, and new-tab button placement.
- [ ] M1.2 Add middle-click tab close and tab context-menu state (close, close others, duplicate, copy path) using `ui.kit.menu_with`.
- [ ] M1.3 Build breadcrumb path state and rendering: root/drive, folder segments, overflow chevron, and click-to-navigate.
- [ ] M1.4 Add address-bar toggle between breadcrumbs and editable path; preserve Enter/Esc behavior and add a path history dropdown.
- [ ] M1.5 Add the search field with leading search glyph, clear button, focus state, and scoped search/filter semantics.
- [ ] M1.6 Rebuild the command bar as grouped Windows 11 commands: New, Cut, Copy, Paste, Rename, Share, Delete, Sort, View, Filter/Search options, and overflow.
- [ ] M1.7 Add disabled, hover, pressed, focus-visible, divider, and overflow-menu behavior for command-bar items.
- [ ] M1.8 Make the address/search/command region reflow at narrow widths without clipping; move secondary commands into overflow.

### M2 — Navigation pane

- [ ] M2.1 Add a testable nav-tree model with node identity, depth, expanded state, selection, icon kind, and lazy children.
- [ ] M2.2 Show Home, Desktop, Documents, Downloads, Pictures, Music, Videos, Quick access/Favorites, This PC, drives, Network, and Recycle Bin where the OS exposes them.
- [ ] M2.3 Render expand/collapse chevrons, indentation, selected/hover rows, icons, drive labels, and scrollable overflow.
- [ ] M2.4 Add nav-pane resize splitter, collapse/expand control, minimum/maximum widths from `theme.blood`, and persisted width.
- [ ] M2.5 Add nav-item context actions: Open in new tab, Pin/Unpin, Copy path, and Expand/Collapse.
- [ ] M2.6 Verify navigation pane on long paths, many drives/favorites, and narrow window widths.

### M3 — File area: views, selection, columns, and inline editing

- [ ] M3.1 Add a view-mode state model: Details, List, Small icons, Medium icons, Large icons, Tiles, and Content.
- [ ] M3.2 Add multi-selection state (anchor, selected set/ranges) with Ctrl/Shift click, Ctrl/Shift arrows, select all, and clear selection; add unit tests.
- [ ] M3.3 Add checkbox selection mode and hover checkboxes without breaking row activation.
- [ ] M3.4 Add keyboard navigation: Up/Down/Home/End/PageUp/PageDown, type-ahead, Enter, Backspace, and focus restoration.
- [ ] M3.5 Replace rename prompt-only flow with inline rename in the file row while retaining F2 and dialog fallback.
- [ ] M3.6 Make Details columns resizable and reorderable; persist widths/order and add optional Date created/Type/Size visibility.
- [ ] M3.7 Build List, icon-grid, Tiles, and Content layouts using the same filtered/ordered entry list and virtualization approach.
- [ ] M3.8 Add grouping state and group headers (None, Name, Date, Type, Size) with collapse/expand.
- [ ] M3.9 Match empty folder, filtered-no-results, loading, and access-denied states to Explorer's layout and copy.

### M4 — Context menus, tooltips, and keyboard parity

- [ ] M4.1 Add reusable context-menu state and positioning for file rows, empty content background, nav items, tabs, and command overflow.
- [ ] M4.2 Implement file/folder context actions: Open, Open in new tab, Cut/Copy/Paste, Copy path, Rename, Delete, Pin/Unpin, Properties.
- [ ] M4.3 Add background context actions: Paste, New folder, View, Sort by, Refresh, Show hidden, and Open terminal where available.
- [ ] M4.4 Add Windows-style shortcut labels, separators, disabled/destructive states, keyboard highlights, and Escape/outside dismissal.
- [ ] M4.5 Add tooltips for icon-only buttons, truncated file names, and nav items.
- [ ] M4.6 Audit every Explorer shortcut currently implemented and add missing common keys with tests where logic is involved.

### M5 — File operations, conflict handling, and progress

- [ ] M5.1 Extend clipboard state and commands to multiple selected paths while preserving cut/copy semantics.
- [ ] M5.2 Add internal pointer drag-and-drop move/copy with drop-target highlight and modifier-key copy behavior.
- [ ] M5.3 Add conflict policy state and dialog: Replace, Skip, Keep both/Rename, Cancel, and Apply to all.
- [ ] M5.4 Add an operation-progress model and non-blocking/chunked copy/move/delete UI if Blood supports it safely; otherwise document the blocking limit.
- [ ] M5.5 Add Undo/Redo for supported operations using an operation history and inverse actions where safe.
- [ ] M5.6 Add a Properties dialog with name/path/type/size/dates first; add read-only attributes and security metadata through FFI later.
- [ ] M5.7 Add Open with, Share, Compress to ZIP, and Extract all through Shell APIs or safe Windows tooling.
- [ ] M5.8 Add a Win32 folder/file picker FFI only where the product needs one, such as choosing a custom nav location.

### M6 — Native Windows shell and high-fidelity chrome

- [ ] M6.1 Investigate custom title-bar/tab-strip integration with the locked Blood window host; implement only if host handle/FFI and message handling are reliable.
- [ ] M6.2 Apply Windows 11 dark/light title-bar and backdrop attributes with DWM FFI where supported; retain a solid fallback.
- [ ] M6.3 Add high-resolution shell thumbnails through `IShellItemImageFactory` or an equivalent cached Win32 path, with fallback icons.
- [ ] M6.4 Investigate hosting the real Windows 11 shell context menu; if impractical, keep the custom menu and add a “Show more options” FFI action.
- [ ] M6.5 Add Recycle Bin enumeration, restore, empty, and per-item delete status through shell APIs.
- [ ] M6.6 Add real search/query support through Windows Search/Shell APIs if available; otherwise add an explicitly labeled recursive search with cancellation and progress.
- [ ] M6.7 Enumerate known shell folders and drives through known-folder/Shell APIs instead of only environment variables and drive letters.
- [ ] M6.8 Investigate libraries, OneDrive, Network, WSL, MTP/phones, and other virtual shell folders; mark unsupported providers clearly rather than faking them.
- [ ] M6.9 Persist window geometry, theme, view mode, column widths, nav width, expanded nodes, tabs, and favorites in a versioned config file.

### M7 — Verification, documentation, and release

- [ ] M7.1 Add tests for multi-selection, nav tree, breadcrumbs, view modes, grouping, conflict policy, menu state, and config migration.
- [ ] M7.2 Run full `blood check`, `blood lint`, `blood test`, and `blood build`; fix all findings before release.
- [ ] M7.3 Complete visual comparison matrix: dark/light, 1280×800, maximized wide window, empty folder, many files, long names, and protected folder.
- [ ] M7.4 Run manual Windows checklist: navigation, tabs, search/filter, file operations, Recycle Bin, menus, drag/drop, high DPI, and keyboard-only use.
- [ ] M7.5 Update `SPEC.md`, `ARCHITECTURE.md`, `README.md`, and screenshots to match the shipped scope; keep unsupported Windows shell features explicit.
- [ ] M7.6 Commit each completed slice separately; push only after the requested slice is green and visually checked.
