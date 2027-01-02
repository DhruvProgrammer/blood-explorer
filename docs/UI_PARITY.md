# Windows 11 Explorer UI parity audit

Last audited: 2027-01-02.

## Capture method

The app was built with `blood build` and captured on Windows at 1920×1080 with a DPI-aware PowerShell screen capture. A non-DPI-aware capture can produce a 1280×720 image that crops the per-monitor-aware Blood window and falsely looks like the right-hand columns are clipped.

Local comparison captures from this pass:

- Default window: `C:\Users\MR.PC\AppData\Local\Temp\opencode\blood_full_dpi.png`
- Maximized window: `C:\Users\MR.PC\AppData\Local\Temp\opencode\blood_wide.png`
- Typed-icon check: `C:\Users\MR.PC\AppData\Local\Temp\opencode\blood_typed_icons.png`

## Current verdict

The main skeleton now resembles Windows 11 File Explorer: tab strip, back/forward/up/refresh controls, path field, search/filter field, command bar, navigation pane, details list, and status bar. The app is still a custom Blood implementation, not a native Explorer embedding.

## Baseline defects and parity gaps

### Chrome and tabs

1. The OS title bar is still a separate native bar above the Blood content. Windows 11 Explorer places tabs and the new-tab control in the caption/tab region with the window controls integrated on the right.
2. The in-app tab strip uses rounded cards and a custom dark title background; native Explorer tabs are flatter and connected to the active content surface.
3. Tab context menus, middle-click close, tab drag/reorder, duplicate tab, and close-other-tabs are missing.

### Address and search row

4. The address control is an editable monospace path field. Explorer also has interactive breadcrumb segments, overflow chevrons, a recent-locations dropdown, and a separate edit mode.
5. The search box is wired to the local name filter. Explorer search uses Windows Search/Shell results, suggestions, date/type filters, and search options.
6. The compact Hidden-files switch label is clipped to `Hid...` at the default window width because its wrapper is fixed at 120 pt.
7. The refresh control is present but the address row lacks the recent/history affordance and copy-path button.

### Command bar

8. Command order is currently New, Rename, Copy, Cut, Paste, Delete, then Pin and theme. Windows 11 groups common file commands as New, Cut, Copy, Paste, Rename, Share, Delete, with Sort/View and overflow nearby.
9. There are no vertical command groups, overflow menu, Share command, Sort menu, or View menu.
10. Disabled command states exist, but hover/pressed/focus styling and tooltips need a visual audit against Fluent states.

### Navigation pane

11. The pane is a flat list of Favorites/Quick access and drives. Explorer has a scrollable tree with Home, Gallery, OneDrive, Quick access, This PC, Network, and Recycle Bin, plus expand/collapse arrows.
12. The pane width is fixed at 208 pt and cannot be resized or collapsed.
13. Drive labels and icons are simplified; Explorer shows capacity bars, used/free space, and richer drive icons.
14. Favorites are session state only unless persistence is added later.

### File list and icons

15. At maximized width the Name, Date modified, Type, and Size columns fit correctly. At smaller widths the fixed columns need responsive rules or horizontal scrolling/column hiding.
16. Columns cannot be resized, reordered, or configured.
17. Only Details view exists. Explorer also has List, small/medium/large icons, Tiles, and Content.
18. Selection is single-row only. Missing: checkboxes, Ctrl/Shift selection, keyboard ranges, and selection rectangles.
19. The Windows Blood backend's `ui.IconKind.File` currently maps paths to a generic document/folder glyph rather than extracting Shell icons. The app now classifies common extensions and chooses Fluent glyphs; real Shell icons and thumbnails remain a native FFI task.
20. File rows lack inline rename, hover checkboxes, file-type badges, thumbnails, and group headers.

### Commands, menus, and file operations

21. No right-click context menu exists on files, folders, empty content, nav items, or tabs.
22. Drag-and-drop move/copy and drop-target highlighting are missing.
23. Rename currently opens a modal; Explorer renames inline in the row.
24. Copy/move operations are synchronous and lack progress, pause/cancel, conflict choices beyond overwrite confirmation, and undo/redo.
25. Properties, Open with, Share, Compress, Extract, and Recycle Bin restoration are missing.

### Visual system and platform integration

26. Dark colors are close but the tab/title background uses a custom blue-black tone instead of Explorer's neutral Mica/backdrop treatment.
27. Light theme exists but should be re-audited against the same reference screenshots.
28. Window size/position, nav width, view mode, column widths, expanded tree state, tabs, and favorites are not persisted.
29. Native Windows features such as Search indexing, Shell virtual folders, OneDrive, Network, WSL, MTP devices, libraries, ACLs, and Shell extensions require Win32/COM work and should not be faked.

## Suggested next implementation order

1. Fix the clipped Hidden switch and make the address/search row reflow.
2. Add minimum window size and responsive details columns.
3. Build the breadcrumb/history state and custom context-menu state with unit tests.
4. Add multi-selection and keyboard navigation before drag-and-drop.
5. Add the nav-tree model and resizable/collapsible pane.
6. Add view modes and column state.
7. Add file-operation progress/conflict/undo state.
8. Add Win32/COM FFI for real Shell icons, thumbnails, file dialogs, Shell menus, Search, and virtual locations.

## Reference project

Feature coverage was cross-checked against [EdenExplorer](https://github.com/mtucciarone/EdenExplorer) (`mtucciarone/EdenExplorer`, MIT License). Its `FEATURES.md` and `src/gui/{icon_system,dragdrop,theme,services}.rs` organization reinforce the need for an icon cache, drag/drop state, theme tokens, and isolated platform services. No EdenExplorer Rust code, translations, or assets are copied into Blood Explorer; the reference is used only for feature and architecture ideas.
