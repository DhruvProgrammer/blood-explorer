# [![Blood Explorer](docs/banner.png)](https://github.com/DhruvProgrammer/blood-explorer)

[![BloodPkg](https://bloodpkg.org/badge/dhruvprogrammer/blood-explorer.svg)](https://bloodpkg.org/pkg/dhruvprogrammer/blood-explorer/)

<p align="center">
  <b>A small Windows file explorer written in Blood.</b><br>
  Inspired by <a href="https://github.com/mtucciarone/EdenExplorer">EdenExplorer</a> and laid out like Windows File Explorer. A native desktop window through Blood's <code>pkg/ui</code>.
</p>

<p align="center">
  <a href="LICENSE"><img alt="MIT License" src="https://shieldcn.dev/badge/license-MIT.svg?size=xs&amp;variant=secondary"></a>
  <img alt="Windows 10 / 11" src="https://shieldcn.dev/badge/platform-Windows_10_%2F_11.svg?size=xs&amp;variant=secondary">
  <a href="https://github.com/anomalyco/blood"><img alt="Written in Blood" src="https://shieldcn.dev/badge/written_in-Blood.svg?size=xs&amp;variant=secondary"></a>
  <img alt="Version 3 complete" src="https://shieldcn.dev/badge/status-v3_complete.svg?size=xs&amp;variant=secondary">
</p>

<p align="center">
  <a href="#quickstart">Quickstart</a> ·
  <a href="#what-works-today">What works today</a> ·
  <a href="#how-its-built">How it's built</a> ·
  <a href="#scope">Scope</a> ·
  <a href="#commands">Commands</a> ·
  <a href="#docs">Docs</a>
</p>

<p align="center">
  <img src="docs/screenshot.png" alt="Blood Explorer window showing the contents of C:\Users\Public" width="820">
</p>

<p align="center">
  <sub>Blood Explorer showing <code>C:\Users\Public</code> in its Windows 11 style dark theme.</sub>
</p>

## Quickstart

Blood Explorer builds from source and runs on Windows 10/11 x64. Versions 1 to 3 of the plan are implemented: browsing, file operations and comfort features.

You need:

- [Blood](https://github.com/anomalyco/blood) `0.0.26`
- Clang 16+ and `lld-link` (the current build was verified with LLVM 23.1.7)
- MSVC C++ Build Tools and the Windows 10/11 SDK headers and libraries

Then, from an x64 terminal:

```sh
gh repo clone DhruvProgrammer/blood-explorer
cd blood-explorer
blood pkg fetch
blood build blood_explorer.main -o blood-explorer.exe
./blood-explorer.exe
```

With no argument the window opens your user folder (`%USERPROFILE%`). Pass a path to show somewhere else:

```sh
./blood-explorer.exe C:\Users\Public
./blood-explorer.exe C:\Windows\System32\drivers\etc
```

Run the checks that are part of the workflow:

```sh
blood check
blood lint
blood test
```

## What works today

### Browsing (Version 1)

- **One native window.** Built with `pkg/ui` over Win32, Direct3D 12 and DirectWrite. No Electron, no WebView.
- **Details table.** Lists entries with Name, Date modified, Type and Size; click a column header to sort and click again to reverse.
- **Navigation.** Back, forward and up with history, plus an editable path bar (`Enter` to go, `Esc` to reset).
- **Sidebar.** Quick Access (Home, Desktop, Documents, Downloads) and drives under This PC. Double-click a folder to open it.
- **Sorting, filtering, hidden files.** Sort by any column, filter by name as you type, and switch hidden entries on or off.
- **Open files.** Double-click a file to open it with its default Windows program.
- **Clear failures.** Missing or protected folders show an error callout with "Try again" and "Go up" instead of crashing.
- **Large folders.** Metadata loads in chunks and only the visible rows are drawn, so the window stays responsive.

### File operations (Version 2)

- **New folder and rename.** `Ctrl+Shift+N` opens a focused "New Folder" prompt; `F2` renames the selected item.
- **Copy, cut, paste.** `Ctrl+C`, `Ctrl+X` and `Ctrl+V` work for files and whole folders.
- **No silent overwrites.** Pasting onto an existing name asks before replacing it.
- **Recycle Bin only.** `Delete` moves the selection to the Recycle Bin, and only after a confirmation dialog.
- **Safe recursion and rollback.** Copying a folder into itself is refused, and an interrupted or failed copy rolls back its partial output.

### Comfort features (Version 3)

- **Tabs.** New tab (`Ctrl+T`), close (`Ctrl+W`), cycle (`Ctrl+Tab`), or click a tab to switch. Each tab keeps its own folder, history and view state.
- **Favorites.** Pin or unpin the current folder (`Ctrl+D`); pinned folders appear under FAVORITES in the sidebar.
- **Dark and light themes.** Toggle with `Ctrl+Shift+D` or the toolbar button.
- **Keyboard shortcuts.** `Alt+Left` / `Alt+Right` / `Alt+Up`, `F5`, `F2`, `Delete`, `Ctrl+C` / `Ctrl+X` / `Ctrl+V`, `Ctrl+Shift+N`, `Ctrl+T` / `Ctrl+Tab` / `Ctrl+W`, `Ctrl+D`, `Ctrl+Shift+D`.

## How it's built

```
user input -> app state update -> file service -> draw
```

| Part | Job | Where |
|---|---|---|
| UI | Draw the window and send user actions | `main.blood` |
| State | Folder, history, selection, sort, filter, V2 operations | `state.blood` |
| Comfort | Tabs, favorites and theme helpers | `comfort.blood` |
| File service | All filesystem access, copy/move helpers | `file_service.blood` |
| Windows layer | Drive list, open file, Recycle Bin (`SHFileOperationW`) | `win_platform.blood`, `win_shell.c` |

Blood's standard `std.sys.Fs` service sits behind the file service, and the UI comes from the `ui` and `ui.app` packages (locked to `v0.0.26` in `package.lock`). State logic stays free of window and filesystem handles, so it can be tested with `std.sys.MemFs` and other fakes.

Current files:

| File | What it holds |
|---|---|
| `package.blood`, `package.lock` | Package manifest and pinned dependencies |
| `main.blood` | `Msg`, `draw`, `on`, tabs, dialogs, shortcuts and entry point |
| `state.blood` | `FolderState`, navigation history, sorting, filtering, V2 operations |
| `comfort.blood` | `ThemeMode`, `Favorite`, tab and favorite helpers |
| `file_service.blood` | `list_entries`, `stat_meta`, `copy_tree`, `move_path`, `kind_label` |
| `win_platform.blood`, `win_shell.c` | Windows FFI: drives, open with default program, Recycle Bin |
| `state_tests.blood` | Tests for browsing, folder cases, sorting, filtering and V2 operations |
| `comfort_tests.blood` | Tests for tabs, favorites and themes |
| `AGENTS.md`, `SPEC.md`, `ARCHITECTURE.md`, `TASKS.md`, `TESTING.md` | Project rules, specification and plan |
| `docs/` | Banner, screenshot and feasibility image |

## Scope

All items in [TASKS.md](TASKS.md) are ticked:

- **Version 1 (read-only):** drives, folders, navigation, sorting, filtering, hidden files, opening files, error handling, large folders.
- **Version 2 (file operations):** new folder, rename, copy, move, confirmed overwrite, confirmed delete to the Recycle Bin.
- **Version 3 (comfort):** tabs, favorites, dark/light theme, keyboard shortcuts.

**Out of scope:** NT-level filesystem access, phones, raw drives, shell context menu, tags, translations.

## Commands

| Goal | Command |
|---|---|
| Run the tests | `blood test` |
| Check the package | `blood check` |
| Lint the package | `blood lint` |
| Build the app | `blood build blood_explorer.main -o blood-explorer.exe` |
| Open a folder | `./blood-explorer.exe C:\Users\Public` |
| Refresh the lock file | `blood pkg lock` |

## Good to know

- **Session state.** Tabs, favorites and the theme live for the run of the app; they start fresh the next time it opens.
- **Windows only.** The UI backend uses Win32, Direct3D 12 and DirectWrite through `pkg/ui`. Blood's Windows desktop support is marked experimental.
- **CPU baseline.** Blood binaries need x86-64-v3 (AVX2). The view-generation CPU needs Clang 16+ and `lld-link`.
- **Pre-alpha language.** Blood and `pkg/ui` are moving targets, so this code is built and locked against Blood `0.0.26`.

## Docs

- [Specification](SPEC.md)
- [Architecture](ARCHITECTURE.md)
- [Tasks](TASKS.md)
- [Testing](TESTING.md)
- [Agent rules](AGENTS.md)
- [Screenshot](docs/screenshot.png)
- [Feasibility screenshot (v0.1.0)](docs/feasibility.png)
- [Banner](docs/banner.png)

## Credits

- Inspired by [EdenExplorer](https://github.com/mtucciarone/EdenExplorer) by mtucciarone (Rust, MIT). No EdenExplorer code or assets have been copied.
- Built with [Blood](https://github.com/anomalyco/blood) and its first-party `pkg/ui` package.
- README layout borrows cues from [blood-browser](https://github.com/context-dot-dev/blood-browser).

## License

[MIT](LICENSE).
