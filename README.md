# [![Blood Explorer](docs/banner.png)](https://github.com/DhruvProgrammer/blood-explorer)

<p align="center">
  <b>A small Windows file explorer written in Blood.</b><br>
  Inspired by <a href="https://github.com/mtucciarone/EdenExplorer">EdenExplorer</a>. A native desktop window through Blood's <code>pkg/ui</code>.
</p>

<p align="center">
  <a href="LICENSE"><img alt="MIT License" src="https://shieldcn.dev/badge/license-MIT.svg?size=xs&amp;variant=secondary"></a>
  <img alt="Windows 10 / 11" src="https://shieldcn.dev/badge/platform-Windows_10_%2F_11.svg?size=xs&amp;variant=secondary">
  <a href="https://github.com/anomalyco/blood"><img alt="Written in Blood" src="https://shieldcn.dev/badge/written_in-Blood.svg?size=xs&amp;variant=secondary"></a>
  <img alt="Feasibility milestone" src="https://shieldcn.dev/badge/status-feasibility_milestone.svg?size=xs&amp;variant=secondary">
</p>

<p align="center">
  <a href="#quickstart">Quickstart</a> ·
  <a href="#what-works-today">What works today</a> ·
  <a href="#roadmap">Roadmap</a> ·
  <a href="#how-its-built">How it's built</a> ·
  <a href="#commands">Commands</a> ·
  <a href="#docs">Docs</a>
</p>

<p align="center">
  <img src="docs/feasibility.png" alt="Blood Explorer window showing the contents of C:\Users\Public" width="820">
</p>

<p align="center">
  <sub>The feasibility check: one real folder (<code>C:\Users\Public</code>) listed in a native Blood window.</sub>
</p>

## Quickstart

Blood Explorer is at the feasibility stage: it builds from source and opens a window listing one folder.

You need **Windows 10/11 x64** with:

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

- **One native window.** Built with `pkg/ui` (`ui.app.run`) over Win32, Direct3D 12 and DirectWrite. No Electron, no WebView.
- **One folder's files.** Lists entries with their name and kind (`Folder`, `File`, `Link`, `Other`) in a scrollable list. Hidden entries are shown for now.
- **Selected folder.** Opens the path passed on the command line, falling back to `%USERPROFILE%` and then `C:\`.
- **Clear failures.** A missing or unreadable folder shows a message in the window instead of crashing.
- **Testable state.** Unit tests cover folder loading, error text, kind labels and row selection without opening a window.

Not built yet: navigation and history, sorting and filtering, drives, opening files, file operations, large-folder handling. Those are the next tasks in [TASKS.md](TASKS.md).

## Roadmap

**Version 1 (read-only)**

- List drives and folders with name, type, size and modified date.
- Open folders; go back, forward and up; editable path bar.
- Sort by column, filter by typing, show or hide hidden files.
- Open a file with its default program.
- Clear message for missing or protected folders.

**Version 2 (file operations)**

- New folder, rename, copy, move.
- Delete to the Recycle Bin only, after confirmation.
- Never overwrite without asking.

**Version 3 (comfort)**

- Tabs, favorites, dark/light theme, keyboard shortcuts.

**Out of scope:** NT-level filesystem access, phones, raw drives, shell context menu, tags, translations.

## How it's built

```
user input -> app state update -> file service -> draw
```

| Part | Job | Where |
|---|---|---|
| UI | Draw the window and send user actions | `main.blood` |
| State | Current folder, selection, future history/sort/filter | `state.blood` |
| File service | All filesystem access | `file_service.blood` |
| Windows layer | Drives, opening files, Recycle Bin (planned) | not written yet |

Blood's standard `std.sys.Fs` service sits behind the file service, and the UI comes from the `ui` and `ui.app` packages (locked to `v0.0.26` in `package.lock`). State logic stays free of window and filesystem handles, so it can be tested with `std.sys.MemFs` and other fakes.

Current files:

| File | What it holds |
|---|---|
| `package.blood`, `package.lock` | Package manifest and pinned dependencies |
| `main.blood` | `Msg`, `draw`, `on`, entry point and window wiring |
| `state.blood` | `FolderState`, `FolderState.open`, `select_row`, `is_selected` |
| `file_service.blood` | `list_entries`, `error_text`, `kind_label` |
| `state_tests.blood` | Tests for loading, errors, labels and selection |
| `AGENTS.md`, `SPEC.md`, `ARCHITECTURE.md`, `TASKS.md`, `TESTING.md` | Project rules, specification and plan |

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

- **Early.** This is a feasibility milestone, not a daily-driver explorer yet. Only the first two items in [TASKS.md](TASKS.md) are ticked.
- **Windows only.** The UI backend uses Win32, Direct3D 12 and DirectWrite through `pkg/ui`. Blood's Windows desktop support is marked experimental.
- **CPU baseline.** Blood binaries need x86-64-v3 (AVX2). The view-generation CPU needs Clang 16+ and `lld-link`.
- **Large folders.** The current folder load and row list are synchronous and unvirtualized. That is fine for the feasibility check and is scheduled for the "Error handling and large folders" task.
- **Hidden files.** They are listed without a marker or toggle until the sorting/filtering task.
- **Pre-alpha language.** Blood and `pkg/ui` are moving targets, so this code is built and locked against Blood `0.0.26`.

## Docs

- [Specification](SPEC.md)
- [Architecture](ARCHITECTURE.md)
- [Tasks](TASKS.md)
- [Testing](TESTING.md)
- [Agent rules](AGENTS.md)
- [Feasibility screenshot](docs/feasibility.png)
- [Banner](docs/banner.png)

## Credits

- Inspired by [EdenExplorer](https://github.com/mtucciarone/EdenExplorer) by mtucciarone (Rust, MIT). No EdenExplorer code or assets have been copied.
- Built with [Blood](https://github.com/anomalyco/blood) and its first-party `pkg/ui` package.
- README layout borrows cues from [blood-browser](https://github.com/context-dot-dev/blood-browser).

## License

[MIT](LICENSE).
