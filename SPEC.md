# Blood Explorer: Windows 10 parity specification

A Windows 10 File Explorer–style file explorer written in Blood, inspired by EdenExplorer. The current target is **Windows 10 File Explorer in dark mode** matching `docs/reference/win10-quick-access.png`. The earlier Windows 11 palette/layout work is a visual baseline only; the ribbon, density, colors, navigation behavior, and feature set follow the Windows 10 brief.

## Constraints

- Blood is locked to `0.0.26` and Windows desktop support is experimental.
- Verify every Blood/UI API with `blood guide` or the locked `pkg/ui` source before use. Do not invent APIs.
- Keep the architecture `input -> state update -> file service -> draw`.
- Put Win32/COM code in C shims behind one Blood platform module.
- State and filesystem logic must remain testable without a window.
- Test file operations only in temporary or in-memory filesystems, never on real user files.
- Do not copy Microsoft icon, image, or screenshot assets into the repository. Obtain icons and thumbnails from Windows at runtime.
- Do not show dead controls. Unavailable commands must be disabled, hidden, or backed by a tracked platform limitation.
- If Blood or the current UI package cannot support a required behavior, stop and document the evidence and options in `docs/SPIKES.md`.

## Product scope

The rebuild covers the Windows 10 Explorer surface and common shell workflows:

- Black title bar, Quick Access toolbar, and collapsible ribbon with File/Home/Share/View and contextual tabs.
- Address/breadcrumb row, recent locations, environment-variable expansion, refresh, and search.
- Expandable navigation tree with Quick access, known user folders, This PC, drives, Network, Recycle Bin, and available cloud locations.
- Quick access Home with frequent folders and recent files; This PC with folders, drives, and capacity information.
- Details, List, Small/Medium/Large icons, Tiles, and Content views.
- Multi-selection, check boxes, keyboard navigation, inline rename, sorting, grouping, columns, tooltips, and state views.
- File and folder context menus, including the shell context menu as an in-scope feature.
- Copy/move progress, conflict decisions, undo, delete confirmation, Recycle Bin behavior, Properties, Folder Options, Open with, ZIP, and sharing/shell actions.
- Cross-application clipboard (`CF_HDROP`) and drag-and-drop when the required window/COM integration is proven.
- Persistent settings for window geometry, views, columns, navigation pane, pins, and per-folder state.
- Live filesystem/device refresh, cancellable search, and responsive large-folder browsing.

## Safety requirements

- Never delete a destination tree that existed before a copy/move operation.
- Copy files to a temporary name and replace the destination only after the new bytes are complete.
- Never act on a truncated Windows path; refuse or correctly support long paths.
- Deletion must distinguish Recycle Bin success from permanent deletion or failure. If a location cannot recycle, warn and require explicit confirmation.
- Long-running operations must not freeze the UI once the M1 concurrency/progress spike proves the supported Blood pattern.

## Out of scope

- Kernel/filesystem-driver work, raw disk editing, or NT-level repair operations.
- Phone/device protocols beyond what documented Windows Shell/Win32 APIs expose safely.
- Bundling Microsoft-owned icons, wallpapers, or other assets.
- Translation/localization unless it is added as a separate milestone.
- Features that Blood `0.0.26` and the locked `pkg/ui` cannot support; those must be documented as blocked rather than faked.
