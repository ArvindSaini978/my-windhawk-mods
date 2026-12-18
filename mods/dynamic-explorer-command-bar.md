# Dynamic Explorer Command Bar

Customize, automate, and extend the **Windows 11 File Explorer command bar** with custom buttons, nested dropdown menus, standalone native shell extension menus (WinRAR, 7-Zip, TeraCopy, NanaZip, etc.), smart argument tokens, dynamic extension-based visibility rules, and a built-in **100% offline Fluent Settings GUI**.

![Dynamic Command Bar Demo](https://raw.githubusercontent.com/ArvindSaini978/my-windhawk-mods/refs/heads/master/assets/decb_preview.gif)

![Dynamic Command Bar GUI](https://raw.githubusercontent.com/ArvindSaini978/my-windhawk-mods/refs/heads/master/assets/decb_gui.png)

Designed for Windows 11 with the WinAppSDK (WinUI 3) File Explorer.

---

## Key Features

* **Built-in Offline Fluent Settings GUI (`internal:Settings`)** — Configure every button, dropdown menu, built-in Explorer button override, hover setting, and layout toggle from a visual frameless window launched directly inside File Explorer—with a live interactive Command Bar preview, drag-to-reorder, searchable Segoe Fluent icon picker, shell extension browser, and JSON/YAML import & export.
* **Standalone Shell Extension Hosting (`shell:clsid:{GUID}`)** — Embed any classic (`IContextMenu`) or modern Windows 11 (`IExplorerCommand`) shell extension directly as a native WinUI 3 toolbar dropdown menu (e.g. WinRAR `{B41DB860-64E4-11D2-9906-E49FADC173CA}`), complete with dynamic multi-file options, icons, and hover-to-open.
* **Custom Buttons & Dynamic Dropdown Menus** — Add single-click toolbar buttons or nested dropdown menus (up to 8 levels deep) with per-sub-item `matchExtensions` filtering, live tokens, and automatic separator deduplication.
* **Silent / Zero-Flash Command Execution (`silent:` / `hidden:`)** — Prefix any console executable or batch script with `silent:` or `hidden:` (e.g. `silent:pwsh.exe`, `silent:cmd.exe`) to launch it via `CreateProcessW` with `CREATE_NO_WINDOW` and zero terminal window flash.
* **Sequential & Parallel Batch Spawning** — Launch an application instance per highlighted item in parallel (`%sel_each%`) or sequentially one-after-another (`%sel_each_seq%`) with unload-safe process waiting.
* **Flexible Ordering & Sorting** — Order buttons and menu items using priority numbers (`order`), supporting integers, decimals (`1.2`, `1.25`), and negative numbers (`-1`).
* **Context-Aware Dynamic Visibility** — Show or hide individual toolbar buttons and submenu items based on highlighted extensions, item types, or selection counts (`single`, `multiple`, `only`, `-exclude`).
* **Dynamic UI Labels & Clamping** — Embed live tokens (`%base%`, `%name%`, `%c%`, `%ext%`, `%d_name%`, `%item_dir%`) directly in toolbar and menu labels with real-time updates (including in-place F2 renames).
* **Secondary Command Bar Placement** — Dock custom actions on the right side of the command bar next to the Details/Preview pane toggles.
* **Theme-Aware & Executable Icons** — Supports Segoe Fluent glyphs, executable names (`cmd.exe`, `winrar.exe`), `.exe`/`.dll`/`.ico`/`.png` paths, Store apps (`shell:AppsFolder\...`), and dual Light/Dark icons via `LightPath | DarkPath`.
* **Hide & Rename Built-in Explorer Buttons** — Declutter the native Windows 11 toolbar and shorten default system labels.
* **Open on Hover** — Open dropdown menus smoothly on cursor hover.

---

## Visual Settings GUI & JSON Config

Click the **Settings gear button** on the File Explorer command bar (or invoke `internal:Settings` from any custom button/menu) to launch the offline Settings GUI:

* **On-Demand Loopback Only:** No background port stays open. An authenticated `127.0.0.1` server starts only while the Settings window is open and terminates automatically when you close it.
* **Atomic JSON Persistence:** Saving writes `%LOCALAPPDATA%\DynamicExplorerCommandBar\config.json` atomically and refreshes all open File Explorer windows immediately without restarting Explorer.
* **Seamless Backwards Compatibility:** Existing Windhawk settings continue working untouched until you save in the GUI, and you can switch back to Windhawk settings or export/import JSON & Windhawk YAML at any time.

---

## Native Shell Extension Menus (`shell:clsid:`)

Create a `menu` item and set its **Command** to `shell:clsid:{GUID}` (or `clsid:{GUID}`). When opened, the mod initializes only that COM handler with Explorer's current selection (or active folder background if nothing is selected) and renders its commands natively inside a WinUI `MenuFlyout`.

* **WinRAR (64-bit):** `shell:clsid:{B41DB860-64E4-11D2-9906-E49FADC173CA}`
* **7-Zip (64-bit):** `shell:clsid:{23170F69-40C1-278A-1000-000100020000}`
* Single-root cascading menus (like WinRAR's top-level `"WinRAR >"` submenu) are automatically unwrapped for one-click access.
* Static child items assigned to the same `Parent Menu ID` can still be combined underneath the shell extension's native items.

---

## Built-in Shell Actions & Command Prefixes

* `internal:Settings` *(or `int:Settings`)* — Opens the built-in offline Fluent Settings GUI.
* `internal:OpenWith` *(or `int:OpenWith`)* — Opens Windows native Open With dialog for the active item.
* `internal:FolderOptions` — Opens Classic Folder Options dialog.
* `internal:TogglePreview` — Toggles the File Explorer Preview pane.
* `internal:ToggleDetails` — Toggles the File Explorer Details pane.
* `silent:<command>` *(or `hidden:<command>`)* — Suppresses console windows when launching CLI tools or scripts (e.g. `silent:pwsh.exe`, `silent:C:\scripts\run.bat`).

---

## Command Parameters & Dynamic Tokens

All named tokens require both `%` delimiters (e.g., `%path%`, `%d%`, `%p%`) so standard Windows environment variables (`%date%`, `%cd%`, `%temp%`) are never corrupted. Classic `%1` is also accepted as a shorthand for `%1%`. Use `%%` for a literal `%`.

| Token | Description | Example Output |
| :--- | :--- | :--- |
| `%sel_each%` | Launches a process per selected item in parallel (capped at 20) | `"C:\Item.rar"` |
| `%sel_each_seq%` | Launches a process per selected item sequentially, waiting for each to finish | `"C:\Item.rar"` |
| `%base%` / `%basename%` | Selected base name(s) without extension (or current item's base name inside `%sel_each%`/`%sel_each_seq%`) | `Archive` |
| `%file_name%` | Always the **first** selected item's base name (preserved inside batch loops for shared output folders) | `Archive1` |
| `%item_dir%` | Parent folder of the current loop item (or first selected item; falls back to active folder) | `C:\Downloads` |
| `%path%` / `%dir%` / `%d%` | Full physical path of the currently active folder | `C:\Projects\App` |
| `%sel%` / `%f%` | All selected items as space-separated quoted paths | `"C:\a.txt" "C:\b.png"` |
| `%1%` / `%1` | Full path of the first selected item | `"C:\Projects\App\Notes.txt"` |
| `%files%` | Space-separated quoted paths of selected regular files only | `"C:\doc.txt"` |
| `%folders%` | Space-separated quoted paths of selected directories only | `"C:\FolderA"` |
| `%name%` / `%n%` | Selected file names only (without directory path) | `"Notes.txt"` |
| `%ext%` | File extension of the active/first selected item | `.rar` |
| `%count%` / `%c%` | Total number of selected items | `3` |
| `%d_smart%` | Selected directory if one is chosen, otherwise falls back to active folder | `C:\Projects\App\Sub` |
| `%d_name%` | Display name of the active folder or virtual location | `App` or `This PC` |
| `%parent%` / `%p%` | Parent folder path of the active tab | `C:\Projects` |
| `%%` | Literal percent sign escape | `%` |

---

## Dynamic File Extension Filtering

Applies to **both top-level toolbar items and dropdown submenu items**:
* Comma-separated rules evaluate with **`OR`** logic; **`+`** evaluates with **`AND`** logic; **`-`** or **`~`** acts as an exclusion veto (global or branch-local inside `+`); **`hide`** permanently hides the item.
* Supported keywords: `*`, `none`, `selected`/`any`, `files`, `folders`, `mixed`, `single`, `multiple`, `single_file`, `multi_file`, `single_folder`, `multi_folder`, `only(ext1, ext2)`, and raw extensions (`rar, zip, 7z`).

---

## Author & Attribution

* **Created and maintained by ArvindSaini978 ([GitHub](https://github.com/ArvindSaini978)).**
* Extended from *Explorer Command Bar* by DanRotaru (MIT), with token expansion adapted from *Explorer Custom Shortcuts* (ArvindSaini978) and thread dispatch from *Explorer Folder Bookmarks Bar* (Maxim Fomin).
