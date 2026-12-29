# Blood file explorer: specification
A small Windows 10/11 file explorer in Blood, inspired by EdenExplorer. It is not a full copy.

## Requirements
Blood on Windows is experimental. It needs x86-64-v3, Clang 16+, lld-link, MSVC C++ Build Tools and the Windows SDK. Use `pkg/ui` for the window.

## Version 1 (read-only)
- List drives and folders: name, type, size, modified date.
- Open folders; go back, forward and up; editable path bar.
- Sort by column, filter by typing, show or hide hidden files.
- Open a file with its default program.
- Clear message for missing or protected folders.

## Version 2
- New folder, rename, copy, move.
- Delete to the Recycle Bin only, after confirmation.
- Never overwrite without asking.

## Version 3
Tabs, favorites, dark/light theme, keyboard shortcuts.

## Out of scope
NT-level filesystem access, phones, raw drives, shell context menu, tags, translations.
