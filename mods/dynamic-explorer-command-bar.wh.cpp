// ==WindhawkMod==
// @id              dynamic-explorer-command-bar
// @name            Dynamic Explorer Command Bar
// @description     Add custom buttons, dropdown menus, standalone native shell extension menus (WinRAR, 7-Zip, etc.), and a visual Settings GUI to the Windows 11 File Explorer command bar
// @version         1.2.0
// @author          ArvindSaini978
// @github          https://github.com/ArvindSaini978
// @homepage        https://github.com/ArvindSaini978/my-windhawk-mods
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ladvapi32 -lgdi32 -lole32 -loleaut32 -lruntimeobject -lshell32 -lshlwapi -luser32 -luuid -lws2_32
// @license         MIT
// ==/WindhawkMod==

// clang-format off

// ==WindhawkModReadme==
/*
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
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- configSource: auto
  $name: Configuration source
  $description: >-
    'Auto (GUI JSON preferred)' uses %LOCALAPPDATA%\DynamicExplorerCommandBar\config.json once saved from the built-in Settings GUI, falling back to Windhawk settings below if the JSON file does not exist yet.
    Switch to 'Windhawk settings only' to ignore config.json.
  $options:
  - auto: Auto (GUI JSON preferred)
  - windhawk: Windhawk settings only
- showSettingsButton: true
  $name: Show Settings GUI button on toolbar
  $description: >-
    Adds a compact gear button at the end of your custom command bar items to open the built-in offline Settings GUI.
    When disabled, you can still open the GUI using 'internal:Settings' on any custom button or menu entry.
- items:
  - - type: button
      $name: Item Type
      $options:
      - button: Single button
      - menu: Dropdown menu container
    - id: "folder_options"
      $name: Item ID
      $description: Unique identifier. Sub-items reference this in their Parent ID field.
    - parent: ""
      $name: Parent Menu ID
      $description: Leave blank for the top toolbar. Set to a Menu ID to place this item inside that menu.
    - order: ""
      $name: Display Order / Priority
      $description: >-
        Optional sorting position. Lower numbers appear first (e.g. 1, 2, 3).
        Decimals (e.g. 1.2, 1.25) can insert items between existing ones, and negative numbers (e.g. -1) place items before unnumbered buttons.
        Leave empty to keep the default list order.
    - command: internal:FolderOptions
      $name: Command
      $description: >-
        Executable path (prefix with 'silent:' or 'hidden:' to suppress console windows, e.g. 'silent:pwsh.exe'), internal command ('internal:Settings', 'internal:OpenWith', 'internal:FolderOptions', 'internal:TogglePreview', 'internal:ToggleDetails'), or native shell extension handler for menu items ('shell:clsid:{GUID}', e.g. WinRAR 'shell:clsid:{B41DB860-64E4-11D2-9906-E49FADC173CA}').
    - parameters: ""
      $name: Parameters
      $description: >-
        Command line arguments. All named tokens require closing %: %path%, %dir%, %d%, %sel%, %sel_each%, %sel_each_seq%, %file_name%, %base%, %item_dir%, %files%, %folders%, %name%, %d_name%, %parent%, %p%, %1% (or %1), and %% for literal %.
    - matchExtensions: ""
      $name: "File extension filter"
      $description: >-
        Works on both toolbar buttons and dropdown submenu items.
        Comma-separated rules evaluate using OR logic. Use '+' for AND (e.g. files + single). Prefix with '-' to exclude (e.g. -exe, -zip).
        Supports extensions (rar, zip, 7z), categories (files, folders), counts (single, multi, single_file), 'none', 'only(ext)', or 'hide'.
        Leave blank or '*' to always show.
    - iconGlyph: E713
      $name: Icon glyph or icon path
      $description: >-
        Fluent icon glyph (e.g. E713), file path (.ico/.dll/.exe/.png), app executable name (cmd.exe, winrar.exe), or empty for executable icon.
        Separate with | for theme-aware icons (Light | Dark, or | Dark).
    - hideIcon: false
      $name: Hide icon
      $description: Don't show an icon for this item.
    - showLabel: false
      $name: Show label
      $description: Show text label next to the icon.
    - labelText: ""
      $name: Custom Label Text
      $description: >-
        Text displayed next to the icon. Supports live tokens (with closing %): %base%, %basename%, %file_name%, %name%, %n%, %1%, %ext%, %count%, %c%, %d_name%, %item_dir%, %dir%, %path%, %d%. Use %% for literal %. If empty, Item ID is used.
    - separatorBefore: false
      $name: Separator before
      $description: Show a separator line before this button or menu item.
    - separatorAfter: false
      $name: Separator after
      $description: Show a separator line after this button or menu item.
  - - type: button
    - id: "open_with"
    - parent: ""
    - order: ""
    - command: internal:OpenWith
    - parameters: ""
    - matchExtensions: "single_file"
    - iconGlyph: "E7AC"
    - hideIcon: false
    - showLabel: true
    - labelText: "Open With"
    - separatorBefore: false
    - separatorAfter: false
  - - type: menu
    - id: "winrar_menu"
    - parent: ""
    - order: ""
    - command: "shell:clsid:{B41DB860-64E4-11D2-9906-E49FADC173CA}"
    - parameters: ""
    - matchExtensions: "selected"
    - iconGlyph: "winrar.exe"
    - hideIcon: false
    - showLabel: true
    - labelText: "WinRAR"
    - separatorBefore: false
    - separatorAfter: false
  - - type: button
    - id: "open_terminal"
    - parent: ""
    - order: ""
    - command: wt.exe
    - parameters: -d "%path%"
    - matchExtensions: ""
    - iconGlyph: "wt.exe"
    - hideIcon: false
    - showLabel: false
    - labelText: "Open Terminal Here"
    - separatorBefore: true
    - separatorAfter: false
  - - type: menu
    - id: "custom_menu"
    - parent: ""
    - order: ""
    - command: ""
    - parameters: ""
    - matchExtensions: ""
    - iconGlyph: "E70D"
    - hideIcon: false
    - showLabel: true
    - labelText: "Commands"
    - separatorBefore: false
    - separatorAfter: false
  - - type: button
    - id: "cmd_here"
    - parent: "custom_menu"
    - order: ""
    - command: cmd.exe
    - parameters: /k cd /d "%path%"
    - matchExtensions: ""
    - iconGlyph: "cmd.exe"
    - hideIcon: false
    - showLabel: false
    - labelText: "Command Prompt"
    - separatorBefore: false
    - separatorAfter: false
  - - type: button
    - id: "open_calc"
    - parent: "custom_menu"
    - order: ""
    - command: calc.exe
    - parameters: ""
    - matchExtensions: ""
    - iconGlyph: "E8EF"
    - hideIcon: false
    - showLabel: false
    - labelText: "Calculator"
    - separatorBefore: false
    - separatorAfter: false
  $name: Toolbar items
  $description: Custom buttons, dropdown menus, and native shell extension menus added to the command bar.
- placeOnSecondaryBar: true
  $name: Place buttons on the right side
  $description: >-
    Show custom buttons on the right side of File Explorer (next to Details
    and Preview pane toggles) instead of the main left toolbar.
- disabledInsteadOfHidden: false
  $name: Disable buttons instead of hiding them
  $description: Gray out inactive buttons and submenu items instead of removing them.
- hideDefaultButtons:
  - new: false
    $name: New
  - separatorAfterNew: false
    $name: Vertical separator after New
  - cut: false
    $name: Cut
  - copy: false
    $name: Copy
  - paste: false
    $name: Paste
  - rename: false
    $name: Rename
  - share: false
    $name: Share
  - delete: false
    $name: Delete
  - separatorAfterDelete: false
    $name: Vertical separator after Delete
  - sort: false
    $name: Sort
  - view: false
    $name: View
  - separatorAfterView: false
    $name: Vertical separator after View
  - moreOptions: false
    $name: See more (the three dots menu)
  - setAsBackground: false
    $name: Set as background
    $description: Shown when an image file is selected.
  - rotateLeft: false
    $name: Rotate left
    $description: Shown when an image file is selected.
  - rotateRight: false
    $name: Rotate right
    $description: Shown when an image file is selected.
  - extractAll: false
    $name: Extract all
    $description: Shown when a zip or other archive file is selected.
  - restoreSelected: false
    $name: Recycle Bin - Restore selected items
    $description: Shown inside the Recycle Bin when items are selected.
  - restoreAll: false
    $name: Recycle Bin - Restore all items
    $description: Shown inside the Recycle Bin when no items are selected.
  - emptyRecycleBin: false
    $name: Recycle Bin - Empty Recycle Bin
    $description: Shown inside the Recycle Bin.
  - details: false
    $name: Details pane toggle
  $name: Hide default toolbar buttons
  $description: Hide the built-in buttons of the File Explorer command bar.
- systemButtonLabels:
  - new: ""
    $name: New button label
    $description: Shorten the New button label. Leave blank to keep default.
  - setAsBackground: ""
    $name: Set as background label
    $description: Shorten the Set as background label. Leave blank to keep default.
  - extractAll: ""
    $name: Extract all label
    $description: Shorten the Extract all label. Leave blank to keep default.
  - rotateLeft: ""
    $name: Rotate left label override
    $description: Shorten the Rotate Left label (e.g., 'Left'). Leave blank to keep default.
  - rotateRight: ""
    $name: Rotate right label override
    $description: Shorten the Rotate Right label (e.g., 'Right'). Leave blank to keep default.
  - restoreSelected: ""
    $name: Recycle Bin - Restore selected items
    $description: Shorten the Recycle Bin restore selected items label (e.g., 'Restore selected'). Leave blank to keep default.
  - restoreAll: ""
    $name: Recycle Bin - Restore all items
    $description: Shorten the Recycle Bin restore all items label (e.g., 'Restore all'). Leave blank to keep default.
  - emptyRecycleBin: ""
    $name: Recycle Bin - Empty Recycle Bin
    $description: Shorten the Empty Recycle Bin button label (e.g., 'Empty bin'). Leave blank to keep default.
  - details: ""
    $name: Details pane button label
    $description: Shorten the Details pane button label (e.g., 'Details' or 'Info'). Leave blank to keep default.
  $name: System button label overrides
  $description: Shorten default Windows toolbar labels that already display text to save horizontal space.
- menuHover:
  - openOnHover: false
    $name: Open menus on hover
    $description: Open dropdown flyout menus automatically when hovering over toolbar buttons.
  - delay: 400
    $name: Hover delay (milliseconds)
    $description: Time in milliseconds to hover before opening the menu flyout.
  $name: Menu hover behavior
  $description: Configure automatic flyout expansion when hovering over dropdown buttons.
*/
// ==/WindhawkModSettings==

// clang-format on

// Include Winsock2 before windows.h to prevent legacy winsock.h collisions
#include <winsock2.h>
#include <ws2tcpip.h>

#include <windhawk_utils.h>
#include <windows.h>

#include <Unknwn.h>
#include <exdisp.h>
#include <knownfolders.h>
#include <objbase.h>
#include <servprov.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>

// Undefine Windows SDK macro that collides with WinRT XAML animation methods
#undef GetCurrentTime

#include <winrt/Microsoft.UI.Content.h>
#include <winrt/Microsoft.UI.Dispatching.h>
#include <winrt/Microsoft.UI.Xaml.Automation.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <winrt/Microsoft.UI.Xaml.Media.Imaging.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/base.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

// Define AppExecLink reparse point tag if missing from older SDK headers
#ifndef IO_REPARSE_TAG_APPEXECLINK
#define IO_REPARSE_TAG_APPEXECLINK (0x8000001BL)
#endif

// ============================================================================
// Lifecycle Synchronization & Concurrency Guards
// ============================================================================

// Atomic flag signaling that the mod is detaching and all callbacks must abort
static std::atomic<bool> g_unloading{false};
// Atomic counter tracking queued DispatcherQueue tasks not yet executed
static std::atomic<int> g_pendingDispatches{0};
// Atomic counter tracking active UI thread callbacks executing mod code
static std::atomic<int> g_uiCallsInProgress{0};

// RAII guard incrementing pending dispatches until the queued lambda completes
struct PendingDispatchScope {
    PendingDispatchScope() { g_pendingDispatches++; }
    ~PendingDispatchScope() { g_pendingDispatches--; }
    PendingDispatchScope(const PendingDispatchScope&) = delete;
    PendingDispatchScope& operator=(const PendingDispatchScope&) = delete;
};

// RAII guard tracking in-flight UI callbacks so Wh_ModUninit drains safely
struct UiCallScope {
    UiCallScope() { g_uiCallsInProgress++; }
    ~UiCallScope() { g_uiCallsInProgress--; }
    UiCallScope(const UiCallScope&) = delete;
    UiCallScope& operator=(const UiCallScope&) = delete;
};

// RAII wrapper managing COM apartment initialization and cleanup on workers
class ComApartmentScope {
   public:
    explicit ComApartmentScope(DWORD coInit)
        : m_hr(CoInitializeEx(nullptr, coInit)) {}
    ~ComApartmentScope() {
        if (SUCCEEDED(m_hr)) {
            CoUninitialize();
        }
    }
    ComApartmentScope(const ComApartmentScope&) = delete;
    ComApartmentScope& operator=(const ComApartmentScope&) = delete;

   private:
    HRESULT m_hr;
};

// RAII wrapper guaranteeing CoTaskMemFree on shell PIDLs
struct UniquePidl {
    LPITEMIDLIST ptr = nullptr;
    UniquePidl() = default;
    explicit UniquePidl(LPITEMIDLIST p) : ptr(p) {}
    ~UniquePidl() { reset(); }
    UniquePidl(const UniquePidl&) = delete;
    UniquePidl& operator=(const UniquePidl&) = delete;
    UniquePidl(UniquePidl&& other) noexcept : ptr(other.ptr) {
        other.ptr = nullptr;
    }
    UniquePidl& operator=(UniquePidl&& other) noexcept {
        if (this != &other) {
            reset();
            ptr = other.ptr;
            other.ptr = nullptr;
        }
        return *this;
    }
    void reset(LPITEMIDLIST p = nullptr) {
        if (ptr) {
            CoTaskMemFree(ptr);
        }
        ptr = p;
    }
    LPITEMIDLIST* put() {
        reset();
        return &ptr;
    }
    explicit operator bool() const { return ptr != nullptr; }
};

// ============================================================================
// Constants & Configuration Data Models
// ============================================================================

// ShellWindows COM CLSID used to enumerate active File Explorer windows/tabs
static constexpr CLSID kCLSID_ShellWindows = {
    0x9ba05972,
    0xf6a8,
    0x11cf,
    {0xa4, 0x42, 0x00, 0xa0, 0xc9, 0x0a, 0x8f, 0x39}};

// Top-level ShellBrowser service GUID used to query active IShellBrowser
static constexpr GUID kSID_STopLevelBrowser = {
    0x4c96be40,
    0x915c,
    0x11cf,
    {0x99, 0xd3, 0x00, 0xaa, 0x00, 0x4a, 0xe8, 0x37}};

// Metadata entry mapping built-in Explorer buttons to SVG icons and Automation
// IDs
struct DefaultButtonDef {
    PCWSTR settingKey;
    PCWSTR svgFileName;
    PCWSTR automationId;
};

// Lookup table for identifying built-in Windows 11 File Explorer command bar
// buttons
static constexpr DefaultButtonDef kDefaultButtons[] = {
    {L"new", L"windows.newitem.svg", nullptr},                          // 0
    {L"cut", L"windows.cut.svg", nullptr},                              // 1
    {L"copy", L"windows.copy.svg", nullptr},                            // 2
    {L"paste", L"windows.paste.svg", nullptr},                          // 3
    {L"rename", L"windows.rename.svg", nullptr},                        // 4
    {L"share", L"windows.modernshare.svg", nullptr},                    // 5
    {L"delete", L"windows.ribbondelete.svg", nullptr},                  // 6
    {L"sort", L"sortby.svg", L"SortAndGroupButton"},                    // 7
    {L"view", L"view.svg", nullptr},                                    // 8
    {L"setAsBackground", L"windows.setdesktopwallpaper.svg", nullptr},  // 9
    {L"rotateLeft", L"windows.rotate270.svg", nullptr},                 // 10
    {L"rotateRight", L"windows.rotate90.svg", nullptr},                 // 11
    {L"extractAll", L"windows.compressedfile.extract.svg", nullptr},    // 12
    {L"details", L"windows.details.svg", L"DetailsPaneToggle"},         // 13
    {L"restoreSelected", L"windows.undelete.svg", L"RestoreSelected"},  // 14
    {L"restoreAll", L"windows.restoreall.svg", L"RestoreAll"},          // 15
    {L"emptyRecycleBin", L"windows.emptyrecyclebin.svg",
     L"EmptyRecycleBin"},  // 16
};

// Operational limits and indices for built-in buttons, hosted menus, and JSON
// GUI
static constexpr int kDefaultButtonCount = ARRAYSIZE(kDefaultButtons);
static constexpr int kNewButtonIndex = 0;
static constexpr int kDeleteButtonIndex = 6;
static constexpr int kViewButtonIndex = 8;
static constexpr int kDetailsButtonIndex = 13;
static constexpr size_t kMaxToolbarLabelLength = 24;
static constexpr size_t kMaxMenuItemLabelLength = 48;
static constexpr size_t kMaxBatchSpawn = 20;
static constexpr size_t kMaxMenuHierarchyDepth = 8;
static constexpr size_t kMaxShellMenuItems = 128;
static constexpr size_t kMaxJsonDepth = 32;
static constexpr size_t kMaxConfigItems = 200;
static constexpr UINT kShellMenuCmdFirst = 1;
static constexpr UINT kShellMenuCmdLast = 0x7FFF;

// Unique XAML element name prefix tagging all controls injected by this mod
static const std::wstring kButtonNamePrefix =
    std::wstring(L"WH_") + WH_MOD_ID + L"_Btn";

// Configuration model representing a custom toolbar button or hierarchical menu
// item
struct ActionItem {
    std::wstring id;
    std::wstring parent;
    std::wstring labelText;
    std::wstring command;
    std::wstring parameters;
    std::wstring matchExtensions;
    std::wstring icon;
    double order = 0.0;
    bool hideIcon = false;
    bool showLabel = false;
    bool isMenu = false;
    bool separatorBefore = false;
    bool separatorAfter = false;
    // Runtime-only flag set when filtering dropdown items with
    // disabledInsteadOfHidden
    bool isEnabled = true;
    std::vector<ActionItem> subItems;

    // Return custom labelText when configured or fall back to the item ID
    std::wstring GetDisplayLabel() const {
        return labelText.empty() ? id : labelText;
    }
};

// Thread-safe global configuration store holding both flat and hierarchical
// settings
struct ModSettings {
    std::mutex mutex;
    bool useGuiJson = true;
    bool loadedFromJson = false;
    bool showSettingsButton = true;
    bool placeOnSecondaryBar = true;
    bool disabledInsteadOfHidden = false;
    bool openMenuOnHover = false;
    int menuHoverDelay = 400;
    // Canonical flat item list preserved losslessly for the Settings GUI and
    // JSON I/O
    std::vector<ActionItem> flatItems;
    // Sorted hierarchical root tree rendered onto Explorer's CommandBar
    std::vector<ActionItem> items;
    bool hideDefaultButtons[kDefaultButtonCount] = {};
    bool hideSeparatorAfterButton[kDefaultButtonCount] = {};
    bool hideMoreButton = false;
    std::wstring customLabels[kDefaultButtonCount];
};

static ModSettings g_settings;

// Cross-section forward declarations for the on-demand Settings GUI and refresh
// loop
static void OpenSettingsGui(HWND hExplorerWnd);
static void StopSettingsServer();
static void RefreshAllExplorerWindows();
static std::vector<ActionItem> BuildItemHierarchy(
    std::vector<ActionItem> const& flatItems);

// ============================================================================
// Per-Thread CommandBar State & Event Revoker Tracking
// ============================================================================

// Per-CommandBar state tracking timers, tokens, cached views, and selection
// fingerprints
struct CommandBarEntry {
    winrt::weak_ref<winrt::Microsoft::UI::Xaml::Controls::CommandBar>
        commandBar;
    winrt::Microsoft::UI::Xaml::DispatcherTimer selectionTimer{nullptr};
    winrt::event_token selectionTickToken{};
    winrt::event_token vectorChangedToken{};
    bool hasVectorChangedToken = false;
    HWND cachedTabWnd = nullptr;
    winrt::com_ptr<IShellBrowser> cachedBrowser{nullptr};
    winrt::com_ptr<IShellView> cachedShellView{nullptr};
    int lastSelectionCount = -1;
    int lastFocusedItem = -1;
    // Lightweight in-memory fingerprint detecting F2 renames and selection
    // swaps
    std::wstring lastSelectionFingerprint;
    bool hasModifiedDefaultLabelPosition = false;
    winrt::Microsoft::UI::Xaml::Controls::CommandBarDefaultLabelPosition
        originalDefaultLabelPosition{
            winrt::Microsoft::UI::Xaml::Controls::
                CommandBarDefaultLabelPosition::Bottom};
};

// Thread-local storage for active CommandBars, coalesced updates, and
// re-entrancy guards
static thread_local std::vector<CommandBarEntry> g_entries;
static thread_local bool g_threadScanned = false;
static thread_local std::unordered_map<void*, bool> g_pendingUpdates;
static thread_local int g_modifyingCommandsDepth = 0;

// Type-erased wrapper holding a WinRT auto-revoker tied to a weak XAML source
struct TrackedRevoker {
    winrt::weak_ref<winrt::Windows::Foundation::IInspectable> source;
    std::function<void()> revoke;
};

static constexpr size_t kRevokersPruneMin = 64;
static thread_local std::vector<TrackedRevoker> g_revokers;
static thread_local size_t g_revokersPruneAt = kRevokersPruneMin;

// Register a WinRT event auto-revoker for pruning and deterministic thread
// teardown
template <typename T, typename Revoker>
static void TrackRevoker(T const& source, Revoker&& revoker) {
    if (g_revokers.size() >= g_revokersPruneAt) {
        std::erase_if(g_revokers, [](TrackedRevoker const& tracked) {
            return !tracked.source.get();
        });
        g_revokersPruneAt = std::max(kRevokersPruneMin, g_revokers.size() * 2);
    }

    auto held =
        std::make_shared<std::decay_t<Revoker>>(std::forward<Revoker>(revoker));
    g_revokers.push_back(
        {winrt::weak_ref<winrt::Windows::Foundation::IInspectable>{source},
         [held]() { held->revoke(); }});
}

// Immediately revoke all registered WinRT event handlers on the current UI
// thread
static void RevokeHandlersForCurrentThread() {
    std::vector<TrackedRevoker> taken;
    taken.swap(g_revokers);
    g_revokersPruneAt = kRevokersPruneMin;

    for (auto const& tracked : taken) {
        try {
            tracked.revoke();
        } catch (...) {
            Wh_Log(L"Error %08X", winrt::to_hresult().value);
        }
    }
}

// Stop the selection polling timer and clear cached COM shell state for an
// entry
static void StopSelectionTimer(CommandBarEntry& entry) {
    if (entry.selectionTimer) {
        try {
            entry.selectionTimer.Stop();
            entry.selectionTimer.Tick(entry.selectionTickToken);
        } catch (...) {
        }
        entry.selectionTimer = nullptr;
        entry.selectionTickToken = {};
    }
    entry.cachedBrowser = nullptr;
    entry.cachedShellView = nullptr;
    entry.cachedTabWnd = nullptr;
    entry.lastSelectionCount = -1;
    entry.lastFocusedItem = -1;
    entry.lastSelectionFingerprint.clear();
}

// Unsubscribe the PrimaryCommands VectorChanged token safely if still
// registered
static void DetachVectorChangedObserver(CommandBarEntry& entry) {
    if (!entry.hasVectorChangedToken) {
        return;
    }
    entry.hasVectorChangedToken = false;
    winrt::event_token token = entry.vectorChangedToken;
    entry.vectorChangedToken = {};
    if (auto cb = entry.commandBar.get()) {
        try {
            cb.PrimaryCommands().VectorChanged(token);
        } catch (...) {
        }
    }
}

// ============================================================================
// String Manipulation, UTF-8 Conversion & Command Path Resolution Utilities
// ============================================================================

// Convert a wide UTF-16 string to UTF-8 for JSON files and HTTP API payloads
static std::string WideToUtf8(std::wstring_view wide) {
    if (wide.empty()) {
        return {};
    }
    int len = WideCharToMultiByte(CP_UTF8, 0, wide.data(),
                                  static_cast<int>(wide.size()), nullptr, 0,
                                  nullptr, nullptr);
    if (len <= 0) {
        return {};
    }
    std::string utf8(static_cast<size_t>(len), '\0');
    WideCharToMultiByte(CP_UTF8, 0, wide.data(), static_cast<int>(wide.size()),
                        utf8.data(), len, nullptr, nullptr);
    return utf8;
}

// Convert a UTF-8 string to wide UTF-16 safely (stripping optional UTF-8 BOM)
static std::wstring Utf8ToWide(std::string_view utf8) {
    if (utf8.size() >= 3 && static_cast<unsigned char>(utf8[0]) == 0xEF &&
        static_cast<unsigned char>(utf8[1]) == 0xBB &&
        static_cast<unsigned char>(utf8[2]) == 0xBF) {
        utf8.remove_prefix(3);
    }
    if (utf8.empty()) {
        return {};
    }
    int len = MultiByteToWideChar(CP_UTF8, 0, utf8.data(),
                                  static_cast<int>(utf8.size()), nullptr, 0);
    if (len <= 0) {
        return {};
    }
    std::wstring wide(static_cast<size_t>(len), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()),
                        wide.data(), len);
    return wide;
}

// Convert a wide string to lowercase in place and return it
static std::wstring ToLower(std::wstring str) {
    for (auto& c : str) {
        c = static_cast<WCHAR>(towlower(c));
    }
    return str;
}

// Expand `%ENV%` environment variable references using the process environment
// block
static std::wstring ExpandEnvVars(std::wstring const& str) {
    if (str.empty()) {
        return str;
    }
    WCHAR buffer[MAX_PATH * 2];
    DWORD length =
        ExpandEnvironmentStringsW(str.c_str(), buffer, ARRAYSIZE(buffer));
    if (length == 0 || length > ARRAYSIZE(buffer)) {
        return str;
    }
    return buffer;
}

// Trim leading and trailing whitespace without altering surrounding quotes
static std::wstring TrimWhitespace(std::wstring str) {
    size_t first = str.find_first_not_of(L" \t\r\n");
    if (first == std::wstring::npos) {
        return L"";
    }
    size_t last = str.find_last_not_of(L" \t\r\n");
    return str.substr(first, last - first + 1);
}

// Strip leading/trailing whitespace and outermost matching double quotes
static std::wstring TrimWhitespaceAndQuotes(std::wstring str) {
    str = TrimWhitespace(std::move(str));
    if (str.size() >= 2 && str.front() == L'"' && str.back() == L'"') {
        str = TrimWhitespace(str.substr(1, str.size() - 2));
    }
    return str;
}

// Clamp a UI label string to maxLen characters and append an ellipsis if
// truncated
static std::wstring TruncateWithEllipsis(
    std::wstring text,
    size_t maxLen = kMaxToolbarLabelLength) {
    if (text.length() > maxLen && maxLen > 3) {
        return text.substr(0, maxLen - 3) + L"...";
    }
    return text;
}

// Extract the base name without MAX_PATH truncation, preserving dotfiles and
// dotted folders
static std::wstring ExtractBaseName(std::wstring_view itemPath,
                                    bool isDirectory = false) {
    if (itemPath.empty()) {
        return L"";
    }

    std::wstring path(itemPath);
    while (path.size() > 3 && (path.back() == L'\\' || path.back() == L'/')) {
        path.pop_back();
    }

    size_t slash = path.find_last_of(L"\\/");
    std::wstring fileName =
        (slash == std::wstring::npos) ? path : path.substr(slash + 1);
    if (fileName.empty() || isDirectory) {
        return fileName;
    }

    size_t dot = fileName.rfind(L'.');
    // Keep dotfiles (e.g. ".gitignore") intact instead of returning an empty
    // string
    if (dot != std::wstring::npos && dot > 0) {
        fileName.resize(dot);
    }
    return fileName;
}

// Extract the parent directory portion of a filesystem path (preserving drive
// roots)
static std::wstring ExtractDirectoryPath(std::wstring_view itemPath) {
    if (itemPath.empty()) {
        return L"";
    }
    std::wstring path(itemPath);
    while (path.size() > 3 && (path.back() == L'\\' || path.back() == L'/')) {
        path.pop_back();
    }
    size_t slash = path.find_last_of(L"\\/");
    if (slash == std::wstring::npos) {
        return L"";
    }
    std::wstring dir = path.substr(0, slash);
    if (dir.length() == 2 && dir[1] == L':') {
        dir += L'\\';
    }
    return dir;
}

// Strip Win32 menu '&' mnemonics (preserving '&&' as '&') and normalize
// accelerator tabs
static std::wstring StripMenuMnemonics(std::wstring_view rawText) {
    std::wstring result;
    result.reserve(rawText.size());
    for (size_t i = 0; i < rawText.size(); i++) {
        WCHAR c = rawText[i];
        if (c == L'&') {
            if (i + 1 < rawText.size() && rawText[i + 1] == L'&') {
                result.push_back(L'&');
                i++;
            }
            continue;
        }
        if (c == L'\t') {
            result += L"  ";
            continue;
        }
        result.push_back(c);
    }
    return result;
}

// Parse a non-negative integer strictly from a string without accepting
// non-digits
static bool TryParseNonNegativeInt(std::wstring_view str, int* outVal) {
    if (str.empty() || !outVal) {
        return false;
    }
    int value = 0;
    for (WCHAR c : str) {
        if (c < L'0' || c > L'9') {
            return false;
        }
        int digit = c - L'0';
        if (value > (INT_MAX - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
    }
    *outVal = value;
    return true;
}

// Wrap a command-line argument in double quotes while escaping trailing
// backslashes
static std::wstring QuoteArg(std::wstring value) {
    if (!value.empty() && value.back() == L'\\') {
        value += L'\\';
    }
    return L"\"" + value + L"\"";
}

// Join multiple paths into a space-separated list of safely quoted arguments
static std::wstring FormatSelectedItemsQuoted(
    std::vector<std::wstring> const& paths) {
    std::wstring formatted;
    for (auto const& p : paths) {
        if (p.empty()) {
            continue;
        }
        std::wstring safe = p;
        if (safe.back() == L'\\') {
            safe += L'\\';
        }
        formatted += L"\"" + safe + L"\" ";
    }
    if (!formatted.empty()) {
        formatted.pop_back();
    }
    return formatted;
}

// Replace token occurrences safely with optional word-boundary checks and
// backslash escaping
static bool ReplacePlaceholder(std::wstring& parameters,
                               std::wstring_view placeholder,
                               std::wstring const& value,
                               bool requireWordBoundary = false) {
    if (placeholder.empty()) {
        return true;
    }

    size_t pos = parameters.find(placeholder);
    while (pos != std::wstring::npos) {
        size_t afterPos = pos + placeholder.size();
        if (requireWordBoundary && afterPos < parameters.size()) {
            WCHAR next = parameters[afterPos];
            if (iswalnum(next) || next == L'_') {
                pos = parameters.find(placeholder, afterPos);
                continue;
            }
        }

        std::wstring replacement = value;
        if (!replacement.empty() && replacement.back() == L'\\' &&
            afterPos < parameters.size() && parameters[afterPos] == L'"') {
            replacement += L'\\';
        }
        parameters.replace(pos, placeholder.size(), replacement);
        pos = parameters.find(placeholder, pos + replacement.size());
    }
    return true;
}

// Strip an optional case-insensitive `silent:` or `hidden:` launch prefix
static std::wstring StripSilentPrefix(std::wstring_view rawCmd,
                                      bool* outSilent = nullptr) {
    std::wstring trimmed = TrimWhitespaceAndQuotes(std::wstring(rawCmd));
    std::wstring_view sv(trimmed);

    constexpr std::wstring_view kSilentPrefix = L"silent:";
    constexpr std::wstring_view kHiddenPrefix = L"hidden:";

    bool isSilent = false;
    if (sv.size() >= kSilentPrefix.size() &&
        _wcsnicmp(sv.data(), kSilentPrefix.data(), kSilentPrefix.size()) == 0) {
        trimmed = TrimWhitespaceAndQuotes(
            std::wstring(sv.substr(kSilentPrefix.size())));
        isSilent = true;
    } else if (sv.size() >= kHiddenPrefix.size() &&
               _wcsnicmp(sv.data(), kHiddenPrefix.data(),
                         kHiddenPrefix.size()) == 0) {
        trimmed = TrimWhitespaceAndQuotes(
            std::wstring(sv.substr(kHiddenPrefix.size())));
        isSilent = true;
    }

    if (outSilent) {
        *outSilent = isSilent;
    }
    return trimmed;
}

// Resolve short executable names (e.g. wt.exe, winrar.exe) via SearchPathW or
// App Paths
static std::wstring ResolveCommandPath(std::wstring const& command) {
    std::wstring expanded = ExpandEnvVars(StripSilentPrefix(command));
    if (expanded.find(L'\\') != std::wstring::npos) {
        return expanded;
    }

    WCHAR resolved[MAX_PATH];
    if (SearchPathW(nullptr, expanded.c_str(), L".exe", ARRAYSIZE(resolved),
                    resolved, nullptr)) {
        return resolved;
    }

    std::wstring keyPath =
        L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\App Paths\\" + expanded;
    if (!ToLower(expanded).ends_with(L".exe")) {
        keyPath += L".exe";
    }

    for (HKEY rootKey : {HKEY_CURRENT_USER, HKEY_LOCAL_MACHINE}) {
        WCHAR buffer[MAX_PATH];
        DWORD size = sizeof(buffer);
        if (RegGetValueW(rootKey, keyPath.c_str(), nullptr, RRF_RT_REG_SZ,
                         nullptr, buffer, &size) == ERROR_SUCCESS &&
            buffer[0]) {
            std::wstring appPath = ExpandEnvVars(buffer);
            if (appPath.size() >= 2 && appPath.front() == L'"' &&
                appPath.back() == L'"') {
                appPath = appPath.substr(1, appPath.size() - 2);
            }
            return appPath;
        }
    }

    return expanded;
}

// Case-insensitively match `internal:<action>` or `int:<action>` while ignoring
// outer whitespace
static bool IsCommandMatch(std::wstring_view cmd,
                           std::wstring_view actionName) {
    while (!cmd.empty() && iswspace(cmd.front())) {
        cmd.remove_prefix(1);
    }
    while (!cmd.empty() && iswspace(cmd.back())) {
        cmd.remove_suffix(1);
    }

    auto matchSuffix = [&](std::wstring_view prefix) -> bool {
        if (cmd.size() != prefix.size() + actionName.size()) {
            return false;
        }
        if (_wcsnicmp(cmd.data(), prefix.data(), prefix.size()) != 0) {
            return false;
        }
        return _wcsnicmp(cmd.data() + prefix.size(), actionName.data(),
                         actionName.size()) == 0;
    };
    return matchSuffix(L"internal:") || matchSuffix(L"int:");
}

// Parse a `shell:clsid:{GUID}` or `clsid:{GUID}` command into a valid COM CLSID
static bool TryExtractShellClsid(std::wstring_view rawCmd, CLSID* outClsid) {
    std::wstring trimmed = TrimWhitespaceAndQuotes(std::wstring(rawCmd));
    if (trimmed.empty()) {
        return false;
    }

    std::wstring_view sv(trimmed);
    constexpr std::wstring_view kShellPrefix = L"shell:clsid:";
    constexpr std::wstring_view kShortPrefix = L"clsid:";

    std::wstring_view guidPart;
    if (sv.size() > kShellPrefix.size() &&
        _wcsnicmp(sv.data(), kShellPrefix.data(), kShellPrefix.size()) == 0) {
        guidPart = sv.substr(kShellPrefix.size());
    } else if (sv.size() > kShortPrefix.size() &&
               _wcsnicmp(sv.data(), kShortPrefix.data(), kShortPrefix.size()) ==
                   0) {
        guidPart = sv.substr(kShortPrefix.size());
    } else {
        return false;
    }

    std::wstring guidStr = TrimWhitespaceAndQuotes(std::wstring(guidPart));
    if (guidStr.empty()) {
        return false;
    }
    if (guidStr.front() != L'{') {
        guidStr.insert(guidStr.begin(), L'{');
    }
    if (guidStr.back() != L'}') {
        guidStr.push_back(L'}');
    }

    CLSID parsed{};
    if (FAILED(CLSIDFromString(guidStr.c_str(), &parsed))) {
        Wh_Log(L"Invalid shell CLSID format: %s", guidStr.c_str());
        return false;
    }
    if (outClsid) {
        *outClsid = parsed;
    }
    return true;
}

// Check whether a command string targets a built-in `internal:` / `int:` action
static bool IsInternalCommand(std::wstring_view cmd) {
    while (!cmd.empty() && iswspace(cmd.front())) {
        cmd.remove_prefix(1);
    }
    constexpr std::wstring_view kInternalPrefix = L"internal:";
    constexpr std::wstring_view kShortPrefix = L"int:";
    return (cmd.size() > kInternalPrefix.size() &&
            _wcsnicmp(cmd.data(), kInternalPrefix.data(),
                      kInternalPrefix.size()) == 0) ||
           (cmd.size() > kShortPrefix.size() &&
            _wcsnicmp(cmd.data(), kShortPrefix.data(), kShortPrefix.size()) ==
                0);
}

// Check whether a command string targets a standalone COM shell extension
// handler
static bool IsShellClsidCommand(std::wstring_view rawCmd) {
    return TryExtractShellClsid(rawCmd, nullptr);
}

// ============================================================================
// Self-Contained UTF-16 JSON Parser & Pretty Serializer (Zero Dependencies)
// ============================================================================

// Lightweight order-preserving JSON DOM value safe on any thread without
// COM/WinRT init
struct JsonValue {
    enum class Type { Null, Bool, Number, String, Array, Object };

    Type type = Type::Null;
    bool boolVal = false;
    double numVal = 0.0;
    std::wstring strVal;
    std::vector<JsonValue> arrVal;
    std::vector<std::pair<std::wstring, JsonValue>> objVal;

    static JsonValue MakeNull() { return JsonValue{}; }
    static JsonValue MakeBool(bool b) {
        JsonValue v;
        v.type = Type::Bool;
        v.boolVal = b;
        return v;
    }
    static JsonValue MakeNumber(double n) {
        JsonValue v;
        v.type = Type::Number;
        v.numVal = std::isfinite(n) ? n : 0.0;
        return v;
    }
    static JsonValue MakeString(std::wstring s) {
        JsonValue v;
        v.type = Type::String;
        v.strVal = std::move(s);
        return v;
    }
    static JsonValue MakeArray() {
        JsonValue v;
        v.type = Type::Array;
        return v;
    }
    static JsonValue MakeObject() {
        JsonValue v;
        v.type = Type::Object;
        return v;
    }

    // Set or insert a key-value member on a JSON object while preserving order
    void Set(std::wstring key, JsonValue val) {
        if (type != Type::Object) {
            type = Type::Object;
            objVal.clear();
        }
        for (auto& kv : objVal) {
            if (kv.first == key) {
                kv.second = std::move(val);
                return;
            }
        }
        objVal.emplace_back(std::move(key), std::move(val));
    }

    // Look up a member by key on a JSON object (returns nullptr if missing)
    JsonValue const* Find(std::wstring_view key) const {
        if (type != Type::Object) {
            return nullptr;
        }
        for (auto const& kv : objVal) {
            if (kv.first == key) {
                return &kv.second;
            }
        }
        return nullptr;
    }

    // Read a boolean field with default fallback (accepts 0/1 numeric booleans
    // too)
    bool GetBool(std::wstring_view key, bool fallback = false) const {
        if (auto const* v = Find(key)) {
            if (v->type == Type::Bool) {
                return v->boolVal;
            }
            if (v->type == Type::Number) {
                return v->numVal != 0.0;
            }
        }
        return fallback;
    }

    // Read a finite double field with default fallback (accepts numeric strings
    // too)
    double GetNumber(std::wstring_view key, double fallback = 0.0) const {
        if (auto const* v = Find(key)) {
            if (v->type == Type::Number && std::isfinite(v->numVal)) {
                return v->numVal;
            }
            if (v->type == Type::String && !v->strVal.empty()) {
                double parsed = _wtof(v->strVal.c_str());
                if (std::isfinite(parsed)) {
                    return parsed;
                }
            }
        }
        return fallback;
    }

    // Read a string field with default fallback
    std::wstring GetString(std::wstring_view key,
                           std::wstring fallback = L"") const {
        if (auto const* v = Find(key)) {
            if (v->type == Type::String) {
                return v->strVal;
            }
        }
        return fallback;
    }
};

// Recursive-descent JSON parser with strict depth capping and UTF-16 escape
// decoding
class JsonParser {
   public:
    explicit JsonParser(std::wstring_view src) : m_src(src) {}

    bool Parse(JsonValue* out) {
        if (!out) {
            return false;
        }
        SkipWs();
        if (!ParseValue(*out, 0)) {
            return false;
        }
        SkipWs();
        return m_pos == m_src.size();
    }

   private:
    std::wstring_view m_src;
    size_t m_pos = 0;

    void SkipWs() {
        while (m_pos < m_src.size()) {
            WCHAR c = m_src[m_pos];
            if (c == L' ' || c == L'\t' || c == L'\r' || c == L'\n') {
                m_pos++;
            } else {
                break;
            }
        }
    }

    bool Consume(WCHAR expected) {
        if (m_pos < m_src.size() && m_src[m_pos] == expected) {
            m_pos++;
            return true;
        }
        return false;
    }

    bool MatchLiteral(std::wstring_view lit) {
        if (m_src.substr(m_pos, lit.size()) == lit) {
            m_pos += lit.size();
            return true;
        }
        return false;
    }

    bool ParseHex4(uint16_t* outUnit) {
        if (m_pos + 4 > m_src.size()) {
            return false;
        }
        uint16_t val = 0;
        for (int i = 0; i < 4; i++) {
            WCHAR c = m_src[m_pos++];
            val <<= 4;
            if (c >= L'0' && c <= L'9') {
                val |= static_cast<uint16_t>(c - L'0');
            } else if (c >= L'a' && c <= L'f') {
                val |= static_cast<uint16_t>(10 + c - L'a');
            } else if (c >= L'A' && c <= L'F') {
                val |= static_cast<uint16_t>(10 + c - L'A');
            } else {
                return false;
            }
        }
        *outUnit = val;
        return true;
    }

    bool ParseString(std::wstring& out) {
        if (!Consume(L'"')) {
            return false;
        }
        out.clear();
        while (m_pos < m_src.size()) {
            WCHAR c = m_src[m_pos++];
            if (c == L'"') {
                return true;
            }
            if (c < 0x20) {
                return false;
            }
            if (c == L'\\') {
                if (m_pos >= m_src.size()) {
                    return false;
                }
                WCHAR esc = m_src[m_pos++];
                switch (esc) {
                    case L'"':
                        out.push_back(L'"');
                        break;
                    case L'\\':
                        out.push_back(L'\\');
                        break;
                    case L'/':
                        out.push_back(L'/');
                        break;
                    case L'b':
                        out.push_back(L'\b');
                        break;
                    case L'f':
                        out.push_back(L'\f');
                        break;
                    case L'n':
                        out.push_back(L'\n');
                        break;
                    case L'r':
                        out.push_back(L'\r');
                        break;
                    case L't':
                        out.push_back(L'\t');
                        break;
                    case L'u': {
                        uint16_t unit = 0;
                        if (!ParseHex4(&unit)) {
                            return false;
                        }
                        out.push_back(static_cast<WCHAR>(unit));
                        break;
                    }
                    default:
                        return false;
                }
            } else {
                out.push_back(c);
            }
        }
        return false;
    }

    bool ParseNumber(JsonValue& out) {
        size_t start = m_pos;
        if (m_pos < m_src.size() && m_src[m_pos] == L'-') {
            m_pos++;
        }
        if (m_pos >= m_src.size() || !iswdigit(m_src[m_pos])) {
            return false;
        }
        if (m_src[m_pos] == L'0') {
            m_pos++;
        } else {
            while (m_pos < m_src.size() && iswdigit(m_src[m_pos])) {
                m_pos++;
            }
        }
        if (m_pos < m_src.size() && m_src[m_pos] == L'.') {
            m_pos++;
            if (m_pos >= m_src.size() || !iswdigit(m_src[m_pos])) {
                return false;
            }
            while (m_pos < m_src.size() && iswdigit(m_src[m_pos])) {
                m_pos++;
            }
        }
        if (m_pos < m_src.size() &&
            (m_src[m_pos] == L'e' || m_src[m_pos] == L'E')) {
            m_pos++;
            if (m_pos < m_src.size() &&
                (m_src[m_pos] == L'+' || m_src[m_pos] == L'-')) {
                m_pos++;
            }
            if (m_pos >= m_src.size() || !iswdigit(m_src[m_pos])) {
                return false;
            }
            while (m_pos < m_src.size() && iswdigit(m_src[m_pos])) {
                m_pos++;
            }
        }

        std::string ascii;
        ascii.reserve(m_pos - start);
        for (size_t i = start; i < m_pos; i++) {
            ascii.push_back(static_cast<char>(m_src[i]));
        }
        char* endPtr = nullptr;
        double val = std::strtod(ascii.c_str(), &endPtr);
        if (endPtr != ascii.c_str() + ascii.size() || !std::isfinite(val)) {
            return false;
        }
        out = JsonValue::MakeNumber(val);
        return true;
    }

    bool ParseArray(JsonValue& out, size_t depth) {
        if (!Consume(L'[')) {
            return false;
        }
        out = JsonValue::MakeArray();
        SkipWs();
        if (Consume(L']')) {
            return true;
        }
        while (true) {
            SkipWs();
            JsonValue elem;
            if (!ParseValue(elem, depth + 1)) {
                return false;
            }
            out.arrVal.push_back(std::move(elem));
            SkipWs();
            if (Consume(L']')) {
                return true;
            }
            if (!Consume(L',')) {
                return false;
            }
        }
    }

    bool ParseObject(JsonValue& out, size_t depth) {
        if (!Consume(L'{')) {
            return false;
        }
        out = JsonValue::MakeObject();
        SkipWs();
        if (Consume(L'}')) {
            return true;
        }
        while (true) {
            SkipWs();
            std::wstring key;
            if (!ParseString(key)) {
                return false;
            }
            SkipWs();
            if (!Consume(L':')) {
                return false;
            }
            SkipWs();
            JsonValue val;
            if (!ParseValue(val, depth + 1)) {
                return false;
            }
            out.Set(std::move(key), std::move(val));
            SkipWs();
            if (Consume(L'}')) {
                return true;
            }
            if (!Consume(L',')) {
                return false;
            }
        }
    }

    bool ParseValue(JsonValue& out, size_t depth) {
        if (depth >= kMaxJsonDepth || m_pos >= m_src.size()) {
            return false;
        }
        WCHAR c = m_src[m_pos];
        if (c == L'"') {
            std::wstring s;
            if (!ParseString(s)) {
                return false;
            }
            out = JsonValue::MakeString(std::move(s));
            return true;
        }
        if (c == L'{') {
            return ParseObject(out, depth);
        }
        if (c == L'[') {
            return ParseArray(out, depth);
        }
        if (c == L't' && MatchLiteral(L"true")) {
            out = JsonValue::MakeBool(true);
            return true;
        }
        if (c == L'f' && MatchLiteral(L"false")) {
            out = JsonValue::MakeBool(false);
            return true;
        }
        if (c == L'n' && MatchLiteral(L"null")) {
            out = JsonValue::MakeNull();
            return true;
        }
        if (c == L'-' || iswdigit(c)) {
            return ParseNumber(out);
        }
        return false;
    }
};

// Parse a UTF-16 JSON document into a JsonValue tree
static bool ParseJson(std::wstring_view src, JsonValue* out) {
    JsonParser parser(src);
    return parser.Parse(out);
}

// Append a JSON-escaped wide string enclosed in double quotes
static void AppendJsonEscapedString(std::wstring& out, std::wstring_view s) {
    out.push_back(L'"');
    for (WCHAR c : s) {
        switch (c) {
            case L'"':
                out += L"\\\"";
                break;
            case L'\\':
                out += L"\\\\";
                break;
            case L'\b':
                out += L"\\b";
                break;
            case L'\f':
                out += L"\\f";
                break;
            case L'\n':
                out += L"\\n";
                break;
            case L'\r':
                out += L"\\r";
                break;
            case L'\t':
                out += L"\\t";
                break;
            default:
                if (c < 0x20) {
                    WCHAR hex[8];
                    swprintf(hex, ARRAYSIZE(hex), L"\\u%04x",
                             static_cast<unsigned int>(c));
                    out += hex;
                } else {
                    out.push_back(c);
                }
                break;
        }
    }
    out.push_back(L'"');
}

// Recursively serialize a JsonValue tree into compact or pretty-printed UTF-16
// JSON
static void SerializeJsonImpl(JsonValue const& val,
                              std::wstring& out,
                              bool pretty,
                              int indent) {
    auto writeIndent = [&](int level) {
        if (pretty) {
            out.append(static_cast<size_t>(level) * 2, L' ');
        }
    };

    switch (val.type) {
        case JsonValue::Type::Null:
            out += L"null";
            break;
        case JsonValue::Type::Bool:
            out += val.boolVal ? L"true" : L"false";
            break;
        case JsonValue::Type::Number: {
            double n = std::isfinite(val.numVal) ? val.numVal : 0.0;
            if (std::floor(n) == n && std::abs(n) < 9007199254740992.0) {
                out += std::to_wstring(static_cast<long long>(n));
            } else {
                WCHAR numBuf[64];
                swprintf(numBuf, ARRAYSIZE(numBuf), L"%.12g", n);
                out += numBuf;
            }
            break;
        }
        case JsonValue::Type::String:
            AppendJsonEscapedString(out, val.strVal);
            break;
        case JsonValue::Type::Array:
            if (val.arrVal.empty()) {
                out += L"[]";
                break;
            }
            out.push_back(L'[');
            if (pretty) {
                out.push_back(L'\n');
            }
            for (size_t i = 0; i < val.arrVal.size(); i++) {
                writeIndent(indent + 1);
                SerializeJsonImpl(val.arrVal[i], out, pretty, indent + 1);
                if (i + 1 < val.arrVal.size()) {
                    out.push_back(L',');
                }
                if (pretty) {
                    out.push_back(L'\n');
                }
            }
            writeIndent(indent);
            out.push_back(L']');
            break;
        case JsonValue::Type::Object:
            if (val.objVal.empty()) {
                out += L"{}";
                break;
            }
            out.push_back(L'{');
            if (pretty) {
                out.push_back(L'\n');
            }
            for (size_t i = 0; i < val.objVal.size(); i++) {
                writeIndent(indent + 1);
                AppendJsonEscapedString(out, val.objVal[i].first);
                out += pretty ? L": " : L":";
                SerializeJsonImpl(val.objVal[i].second, out, pretty,
                                  indent + 1);
                if (i + 1 < val.objVal.size()) {
                    out.push_back(L',');
                }
                if (pretty) {
                    out.push_back(L'\n');
                }
            }
            writeIndent(indent);
            out.push_back(L'}');
            break;
    }
}

// Serialize a JsonValue to a UTF-16 JSON string
static std::wstring SerializeJson(JsonValue const& val, bool pretty = true) {
    std::wstring out;
    out.reserve(1024);
    SerializeJsonImpl(val, out, pretty, 0);
    return out;
}

// ============================================================================
// Zero-Stall Shell Inspection & Explorer Window Discovery
// ============================================================================

// Snapshot of an Explorer tab's active folder, selection paths, and virtual
// status
struct ExplorerContext {
    std::wstring folderPath;
    std::wstring selectedPath;
    std::wstring folderDisplayName;
    std::wstring firstItemDisplayName;
    std::vector<std::wstring> allSelectedPaths;
    std::vector<bool> allSelectedIsDir;
    std::vector<std::wstring> selectedFilesOnly;
    std::vector<std::wstring> selectedFoldersOnly;
    winrt::com_ptr<IShellView> shellView;
    size_t selectionCount = 0;
    bool firstItemIsDirectory = false;
    bool isFilesystemFolder = false;
    bool hasClassifiedSelection = false;
};

// Lightweight in-memory summary of selected item counts and lowercase
// extensions
struct SelectionSummary {
    size_t count = 0;
    size_t fileCount = 0;
    size_t folderCount = 0;
    std::vector<std::wstring> extensions;
};

// Shell selection payload passed to native IContextMenu / IExplorerCommand
// hosts
struct ShellSelectionSnapshot {
    HWND hExplorerWnd = nullptr;
    UniquePidl folderPidl;
    winrt::com_ptr<IDataObject> dataObject;
    winrt::com_ptr<IShellItemArray> shellItems;
    std::wstring folderPath;
    bool hasSelection = false;
    bool isFilesystemFolder = false;
};

// Verify whether a top-level HWND belongs to a File Explorer CabinetWClass
// window
static bool IsExplorerFrame(HWND window) {
    WCHAR className[64]{};
    return window && GetClassNameW(window, className, ARRAYSIZE(className)) &&
           wcscmp(className, L"CabinetWClass") == 0;
}

// Resolve the hosting CabinetWClass HWND for a WinUI 3 XAML element
static HWND GetExplorerWindowForElement(
    winrt::Microsoft::UI::Xaml::FrameworkElement const& element) {
    try {
        if (auto root = element.XamlRoot()) {
            if (auto environment = root.ContentIslandEnvironment()) {
                HWND window =
                    GetAncestor(reinterpret_cast<HWND>(static_cast<uintptr_t>(
                                    environment.AppWindowId().Value)),
                                GA_ROOT);
                if (IsExplorerFrame(window)) {
                    return window;
                }
            }
        }
    } catch (...) {
    }

    HWND window = GetActiveWindow();
    window = window ? GetAncestor(window, GA_ROOT) : nullptr;
    return IsExplorerFrame(window) ? window : nullptr;
}

// Locate the currently visible ShellTabWindowClass HWND in a multi-tab Explorer
// window
static HWND FindActiveTabWindow(HWND hExplorerWnd,
                                HWND hCapturedFocus = nullptr) {
    if (!hExplorerWnd) {
        return nullptr;
    }

    DWORD threadId = GetWindowThreadProcessId(hExplorerWnd, nullptr);
    GUITHREADINFO gti = {sizeof(gti)};
    HWND hFocus = hCapturedFocus
                      ? hCapturedFocus
                      : ((GetGUIThreadInfo(threadId, &gti) && gti.hwndFocus)
                             ? gti.hwndFocus
                             : nullptr);

    for (HWND h = hFocus; h && h != hExplorerWnd; h = GetParent(h)) {
        WCHAR cls[64];
        if (GetClassNameW(h, cls, ARRAYSIZE(cls)) &&
            wcscmp(cls, L"ShellTabWindowClass") == 0 && IsWindowVisible(h)) {
            return h;
        }
    }

    HWND hTab = nullptr;
    while ((hTab = FindWindowExW(hExplorerWnd, hTab, L"ShellTabWindowClass",
                                 nullptr)) != nullptr) {
        if (IsWindowVisible(hTab)) {
            return hTab;
        }
    }
    return nullptr;
}

// Query ShellWindows to find the IShellBrowser matching the active visible tab
static winrt::com_ptr<IShellBrowser> GetActiveShellBrowser(
    HWND hExplorerWnd,
    HWND hCapturedFocus = nullptr) {
    winrt::com_ptr<IShellWindows> shellWindows;
    if (FAILED(CoCreateInstance(kCLSID_ShellWindows, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(shellWindows.put()))) ||
        !shellWindows) {
        return nullptr;
    }

    long count = 0;
    if (FAILED(shellWindows->get_Count(&count)) || count <= 0) {
        return nullptr;
    }

    HWND hTargetRoot =
        hExplorerWnd ? GetAncestor(hExplorerWnd, GA_ROOT) : nullptr;
    HWND hActiveTabWnd = FindActiveTabWindow(hTargetRoot, hCapturedFocus);

    for (long i = 0; i < count; i++) {
        VARIANT index;
        VariantInit(&index);
        index.vt = VT_I4;
        index.lVal = i;

        winrt::com_ptr<IDispatch> dispatch;
        if (FAILED(shellWindows->Item(index, dispatch.put())) || !dispatch) {
            continue;
        }

        auto webBrowser = dispatch.try_as<IWebBrowser2>();
        if (!webBrowser) {
            continue;
        }

        SHANDLE_PTR hWndRaw = 0;
        if (FAILED(webBrowser->get_HWND(&hWndRaw))) {
            continue;
        }

        HWND hBrowserRoot =
            GetAncestor(reinterpret_cast<HWND>(hWndRaw), GA_ROOT);
        if (hTargetRoot && hBrowserRoot != hTargetRoot) {
            continue;
        }

        auto serviceProvider = dispatch.try_as<IServiceProvider>();
        if (!serviceProvider) {
            continue;
        }

        winrt::com_ptr<IShellBrowser> shellBrowser;
        if (FAILED(serviceProvider->QueryService(
                kSID_STopLevelBrowser, IID_PPV_ARGS(shellBrowser.put()))) ||
            !shellBrowser) {
            continue;
        }

        HWND hTabWnd = nullptr;
        if (SUCCEEDED(shellBrowser->GetWindow(&hTabWnd)) && hTabWnd) {
            if (hActiveTabWnd && hTabWnd != hActiveTabWnd) {
                continue;
            }
        }

        return shellBrowser;
    }

    return nullptr;
}

// Retrieve the active IShellView for an Explorer window on the UI thread
static winrt::com_ptr<IShellView> GetActiveShellView(HWND hExplorerWnd) {
    if (!hExplorerWnd) {
        return nullptr;
    }
    if (auto browser = GetActiveShellBrowser(GetAncestor(hExplorerWnd, GA_ROOT),
                                             GetFocus())) {
        winrt::com_ptr<IShellView> sv;
        if (SUCCEEDED(browser->QueryActiveShellView(sv.put())) && sv) {
            return sv;
        }
    }
    return nullptr;
}

// Extract active folder path and native display name purely from PIDLs without
// disk I/O
static void PopulateFolderInfoFast(IShellView* pView,
                                   ExplorerContext& result,
                                   UniquePidl* outFolderPidl = nullptr) {
    if (!pView) {
        return;
    }
    winrt::com_ptr<IShellView> view;
    view.copy_from(pView);
    auto folderView = view.try_as<IFolderView>();
    if (!folderView) {
        return;
    }

    winrt::com_ptr<IPersistFolder2> persistFolder;
    if (FAILED(folderView->GetFolder(IID_PPV_ARGS(persistFolder.put()))) ||
        !persistFolder) {
        return;
    }

    UniquePidl pidl;
    if (FAILED(persistFolder->GetCurFolder(pidl.put())) || !pidl) {
        return;
    }

    winrt::com_ptr<IShellItem> folderItem;
    if (SUCCEEDED(
            SHCreateItemFromIDList(pidl.ptr, IID_PPV_ARGS(folderItem.put()))) &&
        folderItem) {
        PWSTR dispName = nullptr;
        if (SUCCEEDED(
                folderItem->GetDisplayName(SIGDN_NORMALDISPLAY, &dispName)) &&
            dispName) {
            result.folderDisplayName = dispName;
            CoTaskMemFree(dispName);
        }

        SFGAOF attrs = 0;
        if (SUCCEEDED(folderItem->GetAttributes(SFGAO_FILESYSTEM, &attrs)) &&
            (attrs & SFGAO_FILESYSTEM)) {
            PWSTR fsPath = nullptr;
            if (SUCCEEDED(
                    folderItem->GetDisplayName(SIGDN_FILESYSPATH, &fsPath)) &&
                fsPath) {
                if (!(fsPath[0] == L':' && fsPath[1] == L':')) {
                    result.folderPath = fsPath;
                    result.isFilesystemFolder = true;
                }
                CoTaskMemFree(fsPath);
            } else {
                PWSTR parsePath = nullptr;
                if (SUCCEEDED(folderItem->GetDisplayName(
                        SIGDN_DESKTOPABSOLUTEPARSING, &parsePath)) &&
                    parsePath) {
                    if (!(parsePath[0] == L':' && parsePath[1] == L':')) {
                        result.folderPath = parsePath;
                        result.isFilesystemFolder = true;
                    }
                    CoTaskMemFree(parsePath);
                }
            }
        }
    }

    if (outFolderPidl) {
        *outFolderPidl = std::move(pidl);
    }
}

// Capture folder PIDL, IDataObject, and IShellItemArray for native shell
// extension hosting
static ShellSelectionSnapshot CaptureShellSelectionSnapshot(HWND hExplorerWnd,
                                                            IShellView* pView) {
    ShellSelectionSnapshot snap;
    snap.hExplorerWnd = hExplorerWnd;
    if (!pView) {
        return snap;
    }

    ExplorerContext folderInfo;
    PopulateFolderInfoFast(pView, folderInfo, &snap.folderPidl);
    snap.folderPath = std::move(folderInfo.folderPath);
    snap.isFilesystemFolder = folderInfo.isFilesystemFolder;

    winrt::com_ptr<IShellItemArray> items;
    if (SUCCEEDED(
            pView->GetItemObject(SVGIO_SELECTION, IID_PPV_ARGS(items.put()))) &&
        items) {
        DWORD count = 0;
        if (SUCCEEDED(items->GetCount(&count)) && count > 0) {
            snap.hasSelection = true;
            snap.shellItems = std::move(items);
        }
    }

    if (snap.hasSelection) {
        pView->GetItemObject(SVGIO_SELECTION,
                             IID_PPV_ARGS(snap.dataObject.put()));
    } else if (snap.folderPidl) {
        // Wrap the active folder PIDL as a 1-item array for background
        // IExplorerCommand hosts
        LPCITEMIDLIST pidlList[1] = {snap.folderPidl.ptr};
        SHCreateShellItemArrayFromIDLists(1, pidlList, snap.shellItems.put());
    }

    return snap;
}

// Compute a fast zero-I/O fingerprint of the current selection to catch F2
// renames and swaps
static std::wstring ComputeSelectionFingerprint(IShellView* pView,
                                                int selectionCount) {
    if (!pView || selectionCount <= 0) {
        return L"";
    }

    winrt::com_ptr<IShellItemArray> items;
    if (FAILED(
            pView->GetItemObject(SVGIO_SELECTION, IID_PPV_ARGS(items.put()))) ||
        !items) {
        return L"";
    }

    DWORD actualCount = 0;
    if (FAILED(items->GetCount(&actualCount)) || actualCount == 0) {
        return L"";
    }

    auto appendItemName = [&](DWORD idx, std::wstring& out) {
        winrt::com_ptr<IShellItem> item;
        if (SUCCEEDED(items->GetItemAt(idx, item.put())) && item) {
            PWSTR name = nullptr;
            if (SUCCEEDED(
                    item->GetDisplayName(SIGDN_PARENTRELATIVEPARSING, &name)) &&
                name) {
                out += name;
                CoTaskMemFree(name);
            } else if (SUCCEEDED(
                           item->GetDisplayName(SIGDN_NORMALDISPLAY, &name)) &&
                       name) {
                out += name;
                CoTaskMemFree(name);
            }
        }
    };

    std::wstring fp;
    fp.reserve(128);
    appendItemName(0, fp);
    if (actualCount > 1) {
        fp.push_back(L'|');
        appendItemName(actualCount - 1, fp);
    }
    return fp;
}

// Build a zero-disk-I/O context snapshot safe for the UI polling timer and live
// labels
static ExplorerContext GetLightweightContextFromView(IShellView* pView,
                                                     int selectionCount = -1) {
    ExplorerContext result;
    if (!pView) {
        return result;
    }

    result.shellView.copy_from(pView);
    if (selectionCount < 0) {
        if (auto fv = result.shellView.try_as<IFolderView>()) {
            int cnt = 0;
            if (SUCCEEDED(fv->ItemCount(SVGIO_SELECTION, &cnt)) && cnt > 0) {
                selectionCount = cnt;
            }
        }
    }
    result.selectionCount =
        (selectionCount > 0) ? static_cast<size_t>(selectionCount) : 0;

    PopulateFolderInfoFast(pView, result);

    if (result.selectionCount > 0) {
        winrt::com_ptr<IShellItemArray> items;
        if (SUCCEEDED(pView->GetItemObject(SVGIO_SELECTION,
                                           IID_PPV_ARGS(items.put()))) &&
            items) {
            winrt::com_ptr<IShellItem> firstItem;
            if (SUCCEEDED(items->GetItemAt(0, firstItem.put())) && firstItem) {
                PWSTR disp = nullptr;
                if (SUCCEEDED(firstItem->GetDisplayName(SIGDN_NORMALDISPLAY,
                                                        &disp)) &&
                    disp) {
                    result.firstItemDisplayName = disp;
                    CoTaskMemFree(disp);
                }

                SFGAOF attrs = 0;
                if (SUCCEEDED(firstItem->GetAttributes(
                        SFGAO_FILESYSTEM | SFGAO_FOLDER | SFGAO_STREAM,
                        &attrs))) {
                    bool isDir =
                        (attrs & SFGAO_FOLDER) && !(attrs & SFGAO_STREAM);
                    result.firstItemIsDirectory = isDir;

                    if (attrs & SFGAO_FILESYSTEM) {
                        PWSTR fsPath = nullptr;
                        if (SUCCEEDED(firstItem->GetDisplayName(
                                SIGDN_FILESYSPATH, &fsPath)) &&
                            fsPath) {
                            if (!(fsPath[0] == L':' && fsPath[1] == L':')) {
                                result.selectedPath = fsPath;
                                result.allSelectedPaths.push_back(fsPath);
                                result.allSelectedIsDir.push_back(isDir);
                            }
                            CoTaskMemFree(fsPath);
                        } else {
                            PWSTR relParse = nullptr;
                            if (SUCCEEDED(firstItem->GetDisplayName(
                                    SIGDN_PARENTRELATIVEPARSING, &relParse)) &&
                                relParse) {
                                if (!(relParse[0] == L':' &&
                                      relParse[1] == L':')) {
                                    std::wstring combined = result.folderPath;
                                    if (!combined.empty()) {
                                        if (combined.back() != L'\\') {
                                            combined += L'\\';
                                        }
                                        combined += relParse;
                                    } else {
                                        combined = relParse;
                                    }
                                    result.selectedPath = combined;
                                    result.allSelectedPaths.push_back(
                                        std::move(combined));
                                    result.allSelectedIsDir.push_back(isDir);
                                }
                                CoTaskMemFree(relParse);
                            }
                        }
                    }
                }
            }
        }
    }

    return result;
}

// Fallback helper extracting physical paths via CF_HDROP when IShellItemArray
// fails
static std::vector<std::wstring> GetSelectedPathsHDROP(IShellView* psv) {
    std::vector<std::wstring> files;
    if (!psv) {
        return files;
    }

    winrt::com_ptr<IDataObject> pdo;
    if (SUCCEEDED(
            psv->GetItemObject(SVGIO_SELECTION, IID_PPV_ARGS(pdo.put()))) &&
        pdo) {
        FORMATETC fmt = {CF_HDROP, nullptr, DVASPECT_CONTENT, -1,
                         TYMED_HGLOBAL};
        STGMEDIUM stg = {};
        if (SUCCEEDED(pdo->GetData(&fmt, &stg))) {
            HDROP hDrop = static_cast<HDROP>(stg.hGlobal);
            UINT fileCount = DragQueryFileW(hDrop, 0xFFFFFFFF, nullptr, 0);
            for (UINT j = 0; j < fileCount; j++) {
                UINT requiredLen = DragQueryFileW(hDrop, j, nullptr, 0);
                if (requiredLen > 0) {
                    std::vector<WCHAR> pathBuf(requiredLen + 1);
                    if (DragQueryFileW(hDrop, j, pathBuf.data(),
                                       requiredLen + 1)) {
                        files.push_back(pathBuf.data());
                    }
                }
            }
            ReleaseStgMedium(&stg);
        }
    }
    return files;
}

// Capture complete physical selection paths and folder classifications on
// action click
static ExplorerContext GetFullExplorerContext(HWND hExplorerWnd) {
    ExplorerContext result;
    if (!hExplorerWnd) {
        return result;
    }

    result.shellView = GetActiveShellView(hExplorerWnd);
    if (!result.shellView) {
        return result;
    }

    PopulateFolderInfoFast(result.shellView.get(), result);

    winrt::com_ptr<IShellItemArray> items;
    if (SUCCEEDED(result.shellView->GetItemObject(SVGIO_SELECTION,
                                                  IID_PPV_ARGS(items.put()))) &&
        items) {
        DWORD count = 0;
        if (SUCCEEDED(items->GetCount(&count))) {
            result.selectionCount = count;
            result.hasClassifiedSelection = true;

            for (DWORD i = 0; i < count; i++) {
                winrt::com_ptr<IShellItem> item;
                if (FAILED(items->GetItemAt(i, item.put())) || !item) {
                    continue;
                }

                if (i == 0) {
                    PWSTR disp = nullptr;
                    if (SUCCEEDED(
                            item->GetDisplayName(SIGDN_NORMALDISPLAY, &disp)) &&
                        disp) {
                        result.firstItemDisplayName = disp;
                        CoTaskMemFree(disp);
                    }
                }

                SFGAOF attrs = 0;
                if (FAILED(item->GetAttributes(
                        SFGAO_FILESYSTEM | SFGAO_FOLDER | SFGAO_STREAM,
                        &attrs))) {
                    continue;
                }

                bool isDir = (attrs & SFGAO_FOLDER) && !(attrs & SFGAO_STREAM);
                if (i == 0) {
                    result.firstItemIsDirectory = isDir;
                }

                // Skip virtual shell items lacking physical filesystem paths
                if (!(attrs & SFGAO_FILESYSTEM)) {
                    continue;
                }

                PWSTR path = nullptr;
                if (SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)) &&
                    path) {
                    std::wstring fsPath(path);
                    CoTaskMemFree(path);

                    result.allSelectedPaths.push_back(fsPath);
                    result.allSelectedIsDir.push_back(isDir);
                    if (isDir) {
                        result.selectedFoldersOnly.push_back(std::move(fsPath));
                    } else {
                        result.selectedFilesOnly.push_back(std::move(fsPath));
                    }
                }
            }
        }
    }

    if (result.allSelectedPaths.empty() && result.isFilesystemFolder) {
        result.allSelectedPaths = GetSelectedPathsHDROP(result.shellView.get());
        if (!result.allSelectedPaths.empty()) {
            result.hasClassifiedSelection = false;
            result.allSelectedIsDir.clear();
        }
    }

    if (!result.allSelectedPaths.empty()) {
        result.selectedPath = result.allSelectedPaths[0];
        if (!result.allSelectedIsDir.empty()) {
            result.firstItemIsDirectory = result.allSelectedIsDir[0];
        }
    }

    return result;
}

// Summarize selected item counts and extensions in-memory without touching
// storage
static SelectionSummary SummarizeSelection(IShellView* psv) {
    SelectionSummary summary;
    if (!psv) {
        return summary;
    }

    winrt::com_ptr<IShellItemArray> items;
    if (FAILED(
            psv->GetItemObject(SVGIO_SELECTION, IID_PPV_ARGS(items.put()))) ||
        !items) {
        return summary;
    }

    DWORD count = 0;
    if (FAILED(items->GetCount(&count)) || count == 0) {
        return summary;
    }

    summary.count = count;
    summary.extensions.reserve(count);

    for (DWORD i = 0; i < count; i++) {
        winrt::com_ptr<IShellItem> item;
        if (FAILED(items->GetItemAt(i, item.put())) || !item) {
            continue;
        }

        SFGAOF attrs = 0;
        if (SUCCEEDED(
                item->GetAttributes(SFGAO_FOLDER | SFGAO_STREAM, &attrs))) {
            bool isFolder = (attrs & SFGAO_FOLDER) && !(attrs & SFGAO_STREAM);
            if (isFolder) {
                summary.folderCount++;
                summary.extensions.push_back(L"folder");
            } else {
                summary.fileCount++;
                PWSTR displayName = nullptr;
                if (FAILED(item->GetDisplayName(SIGDN_PARENTRELATIVEPARSING,
                                                &displayName)) ||
                    !displayName) {
                    item->GetDisplayName(SIGDN_NORMALDISPLAY, &displayName);
                }
                if (displayName) {
                    PCWSTR ext = PathFindExtensionW(displayName);
                    if (ext && *ext == L'.' && ext[1] != L'\0') {
                        summary.extensions.push_back(ToLower(ext + 1));
                    } else {
                        summary.extensions.push_back(L"file");
                    }
                    CoTaskMemFree(displayName);
                } else {
                    summary.extensions.push_back(L"file");
                }
            }
        }
    }
    return summary;
}

// Resolve a safe working directory on the worker thread, falling back to
// %USERPROFILE%
static std::wstring GetEffectiveWorkingDirectory(
    ExplorerContext const& context) {
    if (context.isFilesystemFolder && !context.folderPath.empty() &&
        PathFileExistsW(context.folderPath.c_str())) {
        return context.folderPath;
    }
    WCHAR userProfile[MAX_PATH];
    if (GetEnvironmentVariableW(L"USERPROFILE", userProfile,
                                ARRAYSIZE(userProfile))) {
        return userProfile;
    }
    WCHAR sysDir[MAX_PATH];
    if (GetSystemDirectoryW(sysDir, ARRAYSIZE(sysDir))) {
        return sysDir;
    }
    return L"C:\\";
}

// Enumerate all CabinetWClass Explorer windows belonging to the current
// explorer.exe
static std::vector<HWND> GetFileExplorerWnds() {
    std::vector<HWND> hWnds;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto& list = *reinterpret_cast<std::vector<HWND>*>(lParam);
            DWORD dwProcessId = 0;
            if (!GetWindowThreadProcessId(hWnd, &dwProcessId) ||
                dwProcessId != GetCurrentProcessId()) {
                return TRUE;
            }
            WCHAR className[64];
            if (GetClassNameW(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"CabinetWClass") == 0) {
                list.push_back(hWnd);
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&hWnds));
    return hWnds;
}

// ============================================================================
// Parameter Token Expansion, Filter Evaluation & Worker Process Execution
// ============================================================================

// Sentinel characters preventing '%' in real filenames from triggering
// secondary passes
static constexpr WCHAR kLiteralPercentSentinel = L'\x01';
static constexpr WCHAR kValuePercentSentinel = L'\x02';

// Mask literal '%' characters inside resolved paths/names so later passes
// cannot corrupt them
static std::wstring MaskPercents(std::wstring value) {
    for (WCHAR& c : value) {
        if (c == L'%') {
            c = kValuePercentSentinel;
        }
    }
    return value;
}

// Restore both escaped '%%' and filename '%' sentinels back to literal '%'
static void UnmaskPercents(std::wstring& text) {
    for (WCHAR& c : text) {
        if (c == kLiteralPercentSentinel || c == kValuePercentSentinel) {
            c = L'%';
        }
    }
}

// Determine whether a selected item at index i is a directory using
// pre-captured flags or fallback
static bool IsSelectedItemDirectory(ExplorerContext const& context,
                                    size_t index) {
    if (index < context.allSelectedIsDir.size()) {
        return context.allSelectedIsDir[index];
    }
    if (index < context.allSelectedPaths.size()) {
        DWORD attr =
            GetFileAttributesW(context.allSelectedPaths[index].c_str());
        return (attr != INVALID_FILE_ATTRIBUTES) &&
               ((attr & FILE_ATTRIBUTE_DIRECTORY) != 0);
    }
    return false;
}

// Expand command-line placeholders safely (named tokens require closing %; %1
// stays word-bounded)
static std::wstring BuildParameters(std::wstring parameters,
                                    ExplorerContext const& context) {
    bool hasPercent = (parameters.find(L'%') != std::wstring::npos);
    bool hasMasked =
        (parameters.find(kValuePercentSentinel) != std::wstring::npos) ||
        (parameters.find(kLiteralPercentSentinel) != std::wstring::npos);

    if (parameters.empty() || (!hasPercent && !hasMasked)) {
        return parameters;
    }

    // Mask escaped literal '%%' sequences before evaluating dynamic tokens
    if (parameters.find(L"%%") != std::wstring::npos) {
        ReplacePlaceholder(parameters, L"%%",
                           std::wstring(1, kLiteralPercentSentinel));
    }

    if (parameters.find(L'%') == std::wstring::npos) {
        UnmaskPercents(parameters);
        return parameters;
    }

    // Classify selected items into files vs. folders using pre-captured
    // attributes
    std::vector<std::wstring> filesOnly;
    std::vector<std::wstring> foldersOnly;
    bool needsItemClassification =
        (parameters.find(L"%files%") != std::wstring::npos ||
         parameters.find(L"%folders%") != std::wstring::npos ||
         parameters.find(L"%d_smart%") != std::wstring::npos);

    if (needsItemClassification) {
        if (context.hasClassifiedSelection) {
            filesOnly = context.selectedFilesOnly;
            foldersOnly = context.selectedFoldersOnly;
        } else {
            for (const auto& item : context.allSelectedPaths) {
                DWORD attr = GetFileAttributesW(item.c_str());
                if (attr != INVALID_FILE_ATTRIBUTES &&
                    (attr & FILE_ATTRIBUTE_DIRECTORY)) {
                    foldersOnly.push_back(item);
                } else if (attr != INVALID_FILE_ATTRIBUTES) {
                    filesOnly.push_back(item);
                }
            }
        }
    }

    // Strip residual batch tokens when invoked without active selection items
    ReplacePlaceholder(parameters, L"\"%sel_each_seq%\"", L"");
    ReplacePlaceholder(parameters, L"%sel_each_seq%", L"");
    ReplacePlaceholder(parameters, L"\"%sel_each%\"", L"");
    ReplacePlaceholder(parameters, L"%sel_each%", L"");

    // Expand %files% and %folders% filtered selection lists
    std::wstring formattedFiles =
        MaskPercents(FormatSelectedItemsQuoted(filesOnly));
    ReplacePlaceholder(parameters, L"\"%files%\"", formattedFiles);
    ReplacePlaceholder(parameters, L"%files%", formattedFiles);

    std::wstring formattedFolders =
        MaskPercents(FormatSelectedItemsQuoted(foldersOnly));
    ReplacePlaceholder(parameters, L"\"%folders%\"", formattedFolders);
    ReplacePlaceholder(parameters, L"%folders%", formattedFolders);

    // Expand %base%, %basename%, and %file_name% (single bare %base% stays
    // unquoted for paths)
    if (parameters.find(L"%base%") != std::wstring::npos ||
        parameters.find(L"%basename%") != std::wstring::npos ||
        parameters.find(L"%file_name%") != std::wstring::npos) {
        std::vector<std::wstring> baseNames;
        baseNames.reserve(context.allSelectedPaths.size());
        for (size_t i = 0; i < context.allSelectedPaths.size(); i++) {
            baseNames.push_back(
                ExtractBaseName(context.allSelectedPaths[i],
                                IsSelectedItemDirectory(context, i)));
        }

        std::wstring quotedBases =
            MaskPercents(FormatSelectedItemsQuoted(baseNames));
        std::wstring bareBases =
            (baseNames.size() == 1) ? MaskPercents(baseNames[0]) : quotedBases;
        std::wstring firstBase = MaskPercents(
            !baseNames.empty() ? baseNames[0]
                               : ExtractBaseName(context.firstItemDisplayName,
                                                 context.firstItemIsDirectory));

        ReplacePlaceholder(parameters, L"\"%basename%\"", quotedBases);
        ReplacePlaceholder(parameters, L"%basename%", bareBases);

        ReplacePlaceholder(parameters, L"\"%base%\"", quotedBases);
        ReplacePlaceholder(parameters, L"%base%", bareBases);

        std::wstring quotedFirstBase =
            firstBase.empty() ? L"" : QuoteArg(firstBase);
        ReplacePlaceholder(parameters, L"\"%file_name%\"", quotedFirstBase);
        ReplacePlaceholder(parameters, L"%file_name%", firstBase);
    }

    // Expand %name% and %n% item filename tokens
    if (parameters.find(L"%n%") != std::wstring::npos ||
        parameters.find(L"%name%") != std::wstring::npos) {
        std::vector<std::wstring> names;
        names.reserve(context.allSelectedPaths.size());
        for (const auto& p : context.allSelectedPaths) {
            PCWSTR name = PathFindFileNameW(p.c_str());
            if (name && *name) {
                names.push_back(name);
            }
        }
        std::wstring quotedNames =
            MaskPercents(FormatSelectedItemsQuoted(names));
        ReplacePlaceholder(parameters, L"\"%name%\"", quotedNames);
        ReplacePlaceholder(parameters, L"%name%", quotedNames);
        ReplacePlaceholder(parameters, L"\"%n%\"", quotedNames);
        ReplacePlaceholder(parameters, L"%n%", quotedNames);
    }

    // Expand %1% and classic word-bounded %1 (never matching %10 or %1_foo)
    if (parameters.find(L"%1") != std::wstring::npos) {
        std::wstring firstItem =
            context.allSelectedPaths.empty()
                ? L""
                : MaskPercents(QuoteArg(context.allSelectedPaths[0]));
        ReplacePlaceholder(parameters, L"\"%1%\"", firstItem);
        ReplacePlaceholder(parameters, L"%1%", firstItem);
        ReplacePlaceholder(parameters, L"\"%1\"", firstItem);
        ReplacePlaceholder(parameters, L"%1", firstItem, true);
    }

    // Expand %ext% extension of first selected file (empty for folders)
    if (parameters.find(L"%ext%") != std::wstring::npos) {
        std::wstring ext;
        if (!context.allSelectedPaths.empty() &&
            !IsSelectedItemDirectory(context, 0)) {
            PCWSTR extPtr =
                PathFindExtensionW(context.allSelectedPaths[0].c_str());
            if (extPtr) {
                ext = MaskPercents(extPtr);
            }
        }
        ReplacePlaceholder(parameters, L"%ext%", ext);
    }

    // Expand %count% and %c% selection count tokens
    size_t totalSelected = context.selectionCount > 0
                               ? context.selectionCount
                               : context.allSelectedPaths.size();
    std::wstring countStr = std::to_wstring(totalSelected);
    ReplacePlaceholder(parameters, L"%count%", countStr);
    ReplacePlaceholder(parameters, L"%c%", countStr);

    // Expand %d_name% using native shell display name (supports This PC /
    // Recycle Bin)
    if (parameters.find(L"%d_name%") != std::wstring::npos) {
        std::wstring dName = context.folderDisplayName;
        if (dName.empty() && !context.folderPath.empty()) {
            std::wstring dir = context.folderPath;
            while (!dir.empty() &&
                   (dir.back() == L'\\' || dir.back() == L'/')) {
                dir.pop_back();
            }
            PCWSTR namePtr = PathFindFileNameW(dir.c_str());
            if (namePtr) {
                dName = namePtr;
            }
        }
        dName = MaskPercents(dName);
        std::wstring quotedDName = dName.empty() ? L"" : QuoteArg(dName);
        ReplacePlaceholder(parameters, L"\"%d_name%\"", quotedDName);
        ReplacePlaceholder(parameters, L"%d_name%", dName);
    }

    // Expand %sel% and %f% full selection list tokens
    if (parameters.find(L"%sel%") != std::wstring::npos ||
        parameters.find(L"%f%") != std::wstring::npos) {
        std::wstring formatted = context.allSelectedPaths.empty()
                                     ? L""
                                     : MaskPercents(FormatSelectedItemsQuoted(
                                           context.allSelectedPaths));
        ReplacePlaceholder(parameters, L"\"%sel%\"", formatted);
        ReplacePlaceholder(parameters, L"%sel%", formatted);
        ReplacePlaceholder(parameters, L"\"%f%\"", formatted);
        ReplacePlaceholder(parameters, L"%f%", formatted);
    }

    // Resolve physical folder path strictly when SFGAO_FILESYSTEM was verified
    std::wstring physicalDir =
        (context.isFilesystemFolder && !context.folderPath.empty())
            ? MaskPercents(context.folderPath)
            : L"";
    std::wstring quotedPhysicalPath =
        physicalDir.empty() ? L"" : QuoteArg(physicalDir);

    // Expand %item_dir% to first selected item's parent directory or active
    // physical folder
    if (parameters.find(L"%item_dir%") != std::wstring::npos) {
        std::wstring itemDir = !context.allSelectedPaths.empty()
                                   ? MaskPercents(ExtractDirectoryPath(
                                         context.allSelectedPaths[0]))
                                   : physicalDir;
        if (itemDir.empty()) {
            itemDir = physicalDir;
        }
        std::wstring quotedItemDir = itemDir.empty() ? L"" : QuoteArg(itemDir);
        ReplacePlaceholder(parameters, L"\"%item_dir%\"", quotedItemDir);
        ReplacePlaceholder(parameters, L"%item_dir%", itemDir);
    }

    // Expand %d_smart% to first selected folder or active physical folder
    if (parameters.find(L"%d_smart%") != std::wstring::npos) {
        std::wstring smartDir =
            !foldersOnly.empty() ? MaskPercents(foldersOnly[0]) : physicalDir;
        std::wstring quotedSmart = smartDir.empty() ? L"" : QuoteArg(smartDir);
        ReplacePlaceholder(parameters, L"\"%d_smart%\"", quotedSmart);
        ReplacePlaceholder(parameters, L"%d_smart%", smartDir);
    }

    // Expand %path%, %dir%, and %d% active directory tokens
    ReplacePlaceholder(parameters, L"\"%path%\"", quotedPhysicalPath);
    ReplacePlaceholder(parameters, L"%path%", physicalDir);

    ReplacePlaceholder(parameters, L"\"%dir%\"", quotedPhysicalPath);
    ReplacePlaceholder(parameters, L"%dir%", physicalDir);

    ReplacePlaceholder(parameters, L"\"%d%\"", quotedPhysicalPath);
    ReplacePlaceholder(parameters, L"%d%", physicalDir);

    // Expand %parent% and %p% parent directory tokens
    if (parameters.find(L"%p%") != std::wstring::npos ||
        parameters.find(L"%parent%") != std::wstring::npos) {
        std::wstring p;
        if (context.isFilesystemFolder && !context.folderPath.empty()) {
            p = MaskPercents(ExtractDirectoryPath(context.folderPath));
        }

        std::wstring quotedParent = p.empty() ? L"" : QuoteArg(p);
        ReplacePlaceholder(parameters, L"\"%parent%\"", quotedParent);
        ReplacePlaceholder(parameters, L"%parent%", p);

        ReplacePlaceholder(parameters, L"\"%p%\"", quotedParent);
        ReplacePlaceholder(parameters, L"%p%", p);
    }

    // Restore both escaped '%%' and literal '%' characters from real filenames
    UnmaskPercents(parameters);
    return parameters;
}

// Resolve dynamic UI button/menu label tokens with zero disk I/O and strict
// closing %
static std::wstring ResolveLabelTokens(std::wstring label,
                                       const ExplorerContext& context) {
    if (label.find(L'%') == std::wstring::npos) {
        return label;
    }

    if (label.find(L"%%") != std::wstring::npos) {
        ReplacePlaceholder(label, L"%%",
                           std::wstring(1, kLiteralPercentSentinel));
    }

    if (label.find(L'%') == std::wstring::npos) {
        UnmaskPercents(label);
        return label;
    }

    size_t countVal = context.selectionCount > 0
                          ? context.selectionCount
                          : context.allSelectedPaths.size();
    std::wstring countStr = std::to_wstring(countVal);
    ReplacePlaceholder(label, L"%count%", countStr);
    ReplacePlaceholder(label, L"%c%", countStr);

    // Determine primary item text from filesystem path or virtual display name
    std::wstring primaryItemRef = !context.allSelectedPaths.empty()
                                      ? context.allSelectedPaths[0]
                                      : context.firstItemDisplayName;

    std::wstring baseName = MaskPercents(
        ExtractBaseName(primaryItemRef, context.firstItemIsDirectory));
    ReplacePlaceholder(label, L"%basename%", baseName);
    ReplacePlaceholder(label, L"%file_name%", baseName);
    ReplacePlaceholder(label, L"%base%", baseName);

    std::wstring fileName;
    if (!primaryItemRef.empty()) {
        PCWSTR n = PathFindFileNameW(primaryItemRef.c_str());
        fileName = MaskPercents((n && *n) ? n : primaryItemRef);
    }
    ReplacePlaceholder(label, L"%name%", fileName);
    ReplacePlaceholder(label, L"%n%", fileName);
    ReplacePlaceholder(label, L"%1%", fileName);
    ReplacePlaceholder(label, L"%1", fileName, true);

    std::wstring ext;
    if (!context.allSelectedPaths.empty() && !context.firstItemIsDirectory) {
        PCWSTR e = PathFindExtensionW(context.allSelectedPaths[0].c_str());
        if (e) {
            ext = MaskPercents(e);
        }
    }
    ReplacePlaceholder(label, L"%ext%", ext);

    std::wstring dName = context.folderDisplayName;
    if (dName.empty() && !context.folderPath.empty()) {
        std::wstring dir = context.folderPath;
        while (!dir.empty() && (dir.back() == L'\\' || dir.back() == L'/')) {
            dir.pop_back();
        }
        PCWSTR dirName = PathFindFileNameW(dir.c_str());
        if (dirName) {
            dName = dirName;
        }
    }
    dName = MaskPercents(dName);
    ReplacePlaceholder(label, L"%d_name%", dName);

    std::wstring safePath =
        context.isFilesystemFolder ? MaskPercents(context.folderPath) : L"";
    std::wstring itemDir =
        !context.allSelectedPaths.empty()
            ? MaskPercents(ExtractDirectoryPath(context.allSelectedPaths[0]))
            : safePath;
    if (itemDir.empty()) {
        itemDir = safePath;
    }
    ReplacePlaceholder(label, L"%item_dir%", itemDir);
    ReplacePlaceholder(label, L"%path%", safePath);
    ReplacePlaceholder(label, L"%dir%", safePath);
    ReplacePlaceholder(label, L"%d%", safePath);

    UnmaskPercents(label);
    return label;
}

// Evaluate matchExtensions boolean expressions (OR `,`, AND `+`, exclusions
// `-`, `only`, `hide`)
static bool ItemMatchesExtensionFilter(const std::wstring& filterPattern,
                                       const SelectionSummary& summary) {
    std::wstring filter = TrimWhitespaceAndQuotes(filterPattern);
    if (filter.empty() || filter == L"*") {
        return true;
    }

    // Check global `hide` / `hidden` override token across word boundaries
    std::wstring lowerFilter = ToLower(filter);
    size_t hPos = 0;
    while ((hPos = lowerFilter.find(L'h', hPos)) != std::wstring::npos) {
        std::wstring_view sv(lowerFilter.c_str() + hPos);
        size_t matchLen = 0;
        if (sv.starts_with(L"hidden")) {
            matchLen = 6;
        } else if (sv.starts_with(L"hide")) {
            matchLen = 4;
        }

        if (matchLen > 0) {
            bool leftBoundary =
                (hPos == 0) ||
                (wcschr(L",;+|/ \t()", lowerFilter[hPos - 1]) != nullptr);
            bool rightBoundary =
                (hPos + matchLen == lowerFilter.size()) ||
                (wcschr(L",;+|/ \t()", lowerFilter[hPos + matchLen]) !=
                 nullptr);
            if (leftBoundary && rightBoundary) {
                return false;
            }
        }
        hPos++;
    }

    // Helper checking whether a normalized exclusion token vetoes the selection
    auto matchesExclusion = [&](const std::wstring& neg) -> bool {
        if (summary.count == 0) {
            return false;
        }
        for (const auto& ext : summary.extensions) {
            bool isDir = (ext == L"folder");
            if (isDir && neg == L"folder") {
                return true;
            }
            if (!isDir && (neg == L"file" || ext == neg)) {
                return true;
            }
        }
        return false;
    };

    // Normalize a negative token prefixed with '-' or '~'
    auto normalizeNegToken = [](std::wstring raw) -> std::wstring {
        if (!raw.empty() && (raw.front() == L'-' || raw.front() == L'~')) {
            raw.erase(raw.begin());
        }
        raw = TrimWhitespaceAndQuotes(raw);
        if (!raw.empty() && raw.front() == L'.') {
            raw.erase(raw.begin());
        }
        raw = ToLower(raw);
        if (raw == L"dir" || raw == L"directory" || raw == L"folders") {
            return L"folder";
        }
        if (raw == L"files") {
            return L"file";
        }
        return raw;
    };

    // Split top-level OR branches and global negative vetoes while respecting
    // parentheses
    std::vector<std::wstring> orBranches;
    std::vector<std::wstring> negativeTokens;

    size_t start = 0;
    int parenDepth = 0;
    for (size_t i = 0; i <= filter.size(); i++) {
        if (i < filter.size()) {
            if (filter[i] == L'(') {
                parenDepth++;
            } else if (filter[i] == L')' && parenDepth > 0) {
                parenDepth--;
            }
        }

        if (i == filter.size() ||
            (parenDepth == 0 && (filter[i] == L',' || filter[i] == L';'))) {
            std::wstring rawToken =
                TrimWhitespaceAndQuotes(filter.substr(start, i - start));
            start = i + 1;

            if (rawToken.empty()) {
                continue;
            }

            std::wstring lower = ToLower(rawToken);
            if (lower == L"hide" || lower == L"hidden") {
                return false;
            }

            if ((rawToken.front() == L'-' || rawToken.front() == L'~') &&
                rawToken.find(L'+') == std::wstring::npos) {
                negativeTokens.push_back(normalizeNegToken(rawToken));
            } else {
                orBranches.push_back(rawToken);
            }
        }
    }

    // Enforce global negative exclusions across all selected items
    for (const auto& neg : negativeTokens) {
        if (matchesExclusion(neg)) {
            return false;
        }
    }

    if (orBranches.empty()) {
        return summary.count > 0;
    }

    // Evaluate a single atomic filter predicate against the selection summary
    auto evalAtomicToken = [&](std::wstring token) -> bool {
        token = ToLower(TrimWhitespaceAndQuotes(token));
        if (token == L"hide" || token == L"hidden") {
            return false;
        }

        // Support branch-local exclusions inside '+' expressions (e.g. files +
        // -zip)
        if (!token.empty() &&
            (token.front() == L'-' || token.front() == L'~')) {
            return !matchesExclusion(normalizeNegToken(token));
        }

        if (token.starts_with(L"only ") || token.starts_with(L"only:") ||
            token.starts_with(L"only=") || token.starts_with(L"only(")) {
            // Require every selected item to be a classified regular file (no
            // vacuous matches)
            if (summary.count == 0 || summary.folderCount > 0 ||
                summary.extensions.size() != summary.count) {
                return false;
            }

            std::wstring content;
            if (token.starts_with(L"only(")) {
                size_t closeParen = token.find(L')', 5);
                if (closeParen == std::wstring::npos) {
                    closeParen = token.size();
                }
                content = token.substr(5, closeParen - 5);
            } else {
                content = token.substr(4);
                if (!content.empty() &&
                    (content.front() == L':' || content.front() == L'=')) {
                    content = content.substr(1);
                }
            }

            std::vector<std::wstring> allowedExts;
            size_t cStart = 0;
            while (cStart < content.size()) {
                size_t cEnd = content.find_first_of(L",;|/ \t", cStart);
                if (cEnd == std::wstring::npos) {
                    cEnd = content.size();
                }
                std::wstring ext = TrimWhitespaceAndQuotes(
                    content.substr(cStart, cEnd - cStart));
                cStart = cEnd + 1;

                if (!ext.empty() && ext.front() == L'.') {
                    ext.erase(ext.begin());
                }
                if (!ext.empty()) {
                    allowedExts.push_back(ext);
                }
            }

            if (allowedExts.empty()) {
                return false;
            }

            for (const auto& ext : summary.extensions) {
                bool matchedAny = false;
                for (const auto& allowed : allowedExts) {
                    if (ext == allowed) {
                        matchedAny = true;
                        break;
                    }
                }
                if (!matchedAny) {
                    return false;
                }
            }
            return true;
        }

        if (!token.empty() && token.front() == L'.') {
            token.erase(token.begin());
        }

        if (token == L"none" || token == L"empty" || token == L"nothing" ||
            token == L"unselected") {
            return summary.count == 0;
        }

        if (summary.count == 0) {
            return false;
        }

        if (token == L"*" || token == L"any" || token == L"selected") {
            return true;
        }
        if (token == L"files" || token == L"file") {
            return summary.fileCount > 0 && summary.folderCount == 0;
        }
        if (token == L"folders" || token == L"folder" || token == L"dir" ||
            token == L"directory") {
            return summary.folderCount > 0 && summary.fileCount == 0;
        }
        if (token == L"mixed" || token == L"mixed_selection") {
            return summary.fileCount > 0 && summary.folderCount > 0;
        }
        if (token == L"single") {
            return summary.count == 1;
        }
        if (token == L"multi" || token == L"multiple") {
            return summary.count >= 2;
        }
        if (token == L"single_file" || token == L"single_files") {
            return summary.fileCount == 1 && summary.folderCount == 0;
        }
        if (token == L"multi_file" || token == L"multi_files") {
            return summary.fileCount >= 2 && summary.folderCount == 0;
        }
        if (token == L"single_folder" || token == L"single_folders") {
            return summary.folderCount == 1 && summary.fileCount == 0;
        }
        if (token == L"multi_folder" || token == L"multi_folders") {
            return summary.folderCount >= 2 && summary.fileCount == 0;
        }

        for (const auto& ext : summary.extensions) {
            if (ext != L"folder" && ext == token) {
                return true;
            }
        }
        return false;
    };

    // Evaluate OR branches where '+' requires all sub-predicates in that branch
    // to pass
    for (const auto& branch : orBranches) {
        bool branchPassed = true;
        size_t bStart = 0;
        int bParen = 0;
        for (size_t i = 0; i <= branch.size(); i++) {
            if (i < branch.size()) {
                if (branch[i] == L'(') {
                    bParen++;
                } else if (branch[i] == L')' && bParen > 0) {
                    bParen--;
                }
            }
            if (i == branch.size() || (bParen == 0 && branch[i] == L'+')) {
                std::wstring subToken =
                    TrimWhitespaceAndQuotes(branch.substr(bStart, i - bStart));
                bStart = i + 1;

                if (subToken.empty()) {
                    continue;
                }
                std::wstring lowerSub = ToLower(subToken);
                if (lowerSub == L"hide" || lowerSub == L"hidden") {
                    return false;
                }
                if (!evalAtomicToken(subToken)) {
                    branchPassed = false;
                    break;
                }
            }
        }

        if (branchPassed) {
            return true;
        }
    }

    return false;
}

// Mutex and handle list tracking background worker threads so Wh_ModUninit
// joins safely
static std::mutex g_launchThreadsMutex;
static std::vector<HANDLE> g_launchThreads;

// Prune completed worker thread handles and record a newly spawned worker
// thread
static void TrackLaunchThread(HANDLE thread) {
    std::lock_guard<std::mutex> lock(g_launchThreadsMutex);
    for (auto it = g_launchThreads.begin(); it != g_launchThreads.end();) {
        if (WaitForSingleObject(*it, 0) == WAIT_OBJECT_0) {
            CloseHandle(*it);
            it = g_launchThreads.erase(it);
        } else {
            ++it;
        }
    }
    g_launchThreads.push_back(thread);
}

// Wait for all active background worker threads to finish before DLL unload
static void WaitForLaunchThreads() {
    std::vector<HANDLE> threads;
    {
        std::lock_guard<std::mutex> lock(g_launchThreadsMutex);
        threads.swap(g_launchThreads);
    }
    for (HANDLE thread : threads) {
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
    }
}

// Spawn a COM STA background worker thread for shell and process work off the
// UI thread
static void RunShellWorkOnWorkerThread(std::function<void()> work) {
    if (g_unloading) {
        return;
    }
    auto* pWork = new std::function<void()>(std::move(work));
    HANDLE thread = CreateThread(
        nullptr, 0,
        [](LPVOID lpParam) -> DWORD {
            std::unique_ptr<std::function<void()>> workPtr(
                reinterpret_cast<std::function<void()>*>(lpParam));
            if (g_unloading) {
                return 0;
            }
            ComApartmentScope comScope(COINIT_APARTMENTTHREADED |
                                       COINIT_DISABLE_OLE1DDE);
            try {
                (*workPtr)();
            } catch (...) {
                Wh_Log(L"Error %08X", winrt::to_hresult().value);
            }
            return 0;
        },
        pWork, 0, nullptr);

    if (thread) {
        TrackLaunchThread(thread);
    } else {
        delete pWork;
    }
}

// Wait for a child process handle in 100ms slices so Wh_ModUninit never
// deadlocks
static void WaitForProcessUnloadSafe(HANDLE hProcess) {
    if (!hProcess) {
        return;
    }
    while (!g_unloading) {
        if (WaitForSingleObject(hProcess, 100) != WAIT_TIMEOUT) {
            break;
        }
    }
}

// Launch an executable or batch script via CreateProcessW with CREATE_NO_WINDOW
// (zero flash)
static bool TryExecuteProcessSilent(std::wstring const& command,
                                    std::wstring const& parameters,
                                    std::wstring const& workingDir,
                                    bool waitForExit) {
    std::wstring lowerCmd = ToLower(command);
    bool isExe = lowerCmd.ends_with(L".exe");
    bool isBatch = lowerCmd.ends_with(L".bat") || lowerCmd.ends_with(L".cmd");
    if (!isExe && !isBatch) {
        return false;
    }

    std::wstring appName;
    std::wstring cmdLine;
    if (isExe) {
        if (PathFileExistsW(command.c_str())) {
            appName = command;
        }
        cmdLine = QuoteArg(command);
        if (!parameters.empty()) {
            cmdLine += L' ';
            cmdLine += parameters;
        }
    } else {
        appName = ResolveCommandPath(L"cmd.exe");
        cmdLine = L"\"cmd.exe\" /c \"" + QuoteArg(command);
        if (!parameters.empty()) {
            cmdLine += L' ';
            cmdLine += parameters;
        }
        cmdLine += L'"';
    }

    std::vector<WCHAR> mutableCmdLine(cmdLine.begin(), cmdLine.end());
    mutableCmdLine.push_back(L'\0');

    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;

    PROCESS_INFORMATION pi{};
    BOOL created = CreateProcessW(
        appName.empty() ? nullptr : appName.c_str(), mutableCmdLine.data(),
        nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr,
        !workingDir.empty() ? workingDir.c_str() : nullptr, &si, &pi);

    if (!created) {
        return false;
    }

    CloseHandle(pi.hThread);
    if (waitForExit) {
        WaitForProcessUnloadSafe(pi.hProcess);
    }
    CloseHandle(pi.hProcess);
    return true;
}

// Invoke a process on the worker thread with optional zero-flash hiding and
// sequential waiting
static void ExecuteProcess(std::wstring const& command,
                           std::wstring const& parameters,
                           std::wstring const& workingDir,
                           bool waitForExit = false,
                           bool hideWindow = false) {
    if (hideWindow &&
        TryExecuteProcessSilent(command, parameters, workingDir, waitForExit)) {
        return;
    }

    SHELLEXECUTEINFOW execInfo{};
    execInfo.cbSize = sizeof(execInfo);
    execInfo.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_NOASYNC;
    if (waitForExit) {
        execInfo.fMask |= SEE_MASK_NOCLOSEPROCESS;
    }
    execInfo.lpFile = command.c_str();
    execInfo.lpParameters = parameters.empty() ? nullptr : parameters.c_str();
    execInfo.lpDirectory = !workingDir.empty() ? workingDir.c_str() : nullptr;
    execInfo.nShow = hideWindow ? SW_HIDE : SW_SHOWNORMAL;

    if (!ShellExecuteExW(&execInfo)) {
        Wh_Log(L"ShellExecuteExW failed for %s: %u", command.c_str(),
               GetLastError());
        return;
    }

    if (waitForExit && execInfo.hProcess) {
        WaitForProcessUnloadSafe(execInfo.hProcess);
        CloseHandle(execInfo.hProcess);
    }
}

// Resolve command path, working directory, and parallel/sequential batch tokens
// on worker
static void LaunchItemForWindow(HWND hExplorerWnd,
                                ActionItem const& item,
                                ExplorerContext const& capturedContext) {
    bool hideWindow = false;
    std::wstring rawCommand = StripSilentPrefix(item.command, &hideWindow);
    if (rawCommand.empty()) {
        return;
    }

    std::wstring command = ResolveCommandPath(rawCommand);
    Wh_Log(L"Launching %s%s for window %08X, path: %s",
           hideWindow ? L"[silent] " : L"", rawCommand.c_str(),
           static_cast<DWORD>(reinterpret_cast<ULONG_PTR>(hExplorerWnd)),
           capturedContext.folderPath.c_str());

    std::wstring workingDir = GetEffectiveWorkingDirectory(capturedContext);

    bool isSequentialBatch =
        (item.parameters.find(L"%sel_each_seq%") != std::wstring::npos);
    bool isParallelBatch =
        !isSequentialBatch &&
        (item.parameters.find(L"%sel_each%") != std::wstring::npos);

    if (isSequentialBatch || isParallelBatch) {
        if (capturedContext.allSelectedPaths.empty()) {
            // Skip launching empty per-item batch commands in virtual views
            // with no files
            if (!capturedContext.isFilesystemFolder &&
                capturedContext.selectionCount > 0) {
                Wh_Log(
                    L"Skipping batch token in virtual folder without "
                    L"filesystem items");
                return;
            }
            std::wstring param =
                BuildParameters(item.parameters, capturedContext);
            ExecuteProcess(command, param, workingDir, isSequentialBatch,
                           hideWindow);
            return;
        }

        size_t count =
            std::min(capturedContext.allSelectedPaths.size(), kMaxBatchSpawn);
        for (size_t i = 0; i < count; i++) {
            if (g_unloading) {
                break;
            }

            const auto& path = capturedContext.allSelectedPaths[i];
            bool isDir = IsSelectedItemDirectory(capturedContext, i);
            std::wstring param = item.parameters;

            // Mask escaped literal '%%' before expanding per-item batch tokens
            if (param.find(L"%%") != std::wstring::npos) {
                ReplacePlaceholder(param, L"%%",
                                   std::wstring(1, kLiteralPercentSentinel));
            }

            std::wstring quotedPath = MaskPercents(QuoteArg(path));
            if (isSequentialBatch) {
                ReplacePlaceholder(param, L"\"%sel_each_seq%\"", quotedPath);
                ReplacePlaceholder(param, L"%sel_each_seq%", quotedPath);
            } else {
                ReplacePlaceholder(param, L"\"%sel_each%\"", quotedPath);
                ReplacePlaceholder(param, L"%sel_each%", quotedPath);
            }

            // Expand per-item tokens while leaving %file_name% pinned to the
            // first item
            PCWSTR namePtr = PathFindFileNameW(path.c_str());
            PCWSTR extPtr = isDir ? nullptr : PathFindExtensionW(path.c_str());
            std::wstring baseName = MaskPercents(ExtractBaseName(path, isDir));
            std::wstring quotedBase =
                baseName.empty() ? L"" : QuoteArg(baseName);
            std::wstring itemDir = MaskPercents(ExtractDirectoryPath(path));
            if (itemDir.empty() && capturedContext.isFilesystemFolder) {
                itemDir = MaskPercents(capturedContext.folderPath);
            }

            std::wstring rawName = namePtr ? MaskPercents(namePtr) : L"";
            std::wstring quotedName = rawName.empty() ? L"" : QuoteArg(rawName);
            std::wstring safeUnquotedName =
                (!rawName.empty() && rawName.find(L' ') != std::wstring::npos)
                    ? quotedName
                    : rawName;

            ReplacePlaceholder(param, L"\"%basename%\"", quotedBase);
            ReplacePlaceholder(param, L"%basename%", baseName);
            ReplacePlaceholder(param, L"\"%base%\"", quotedBase);
            ReplacePlaceholder(param, L"%base%", baseName);

            std::wstring quotedItemDir =
                itemDir.empty() ? L"" : QuoteArg(itemDir);
            ReplacePlaceholder(param, L"\"%item_dir%\"", quotedItemDir);
            ReplacePlaceholder(param, L"%item_dir%", itemDir);

            ReplacePlaceholder(param, L"\"%name%\"", quotedName);
            ReplacePlaceholder(param, L"\"%n%\"", quotedName);
            ReplacePlaceholder(param, L"%name%", safeUnquotedName);
            ReplacePlaceholder(param, L"%n%", safeUnquotedName);

            std::wstring extStr = extPtr ? MaskPercents(extPtr) : L"";
            ReplacePlaceholder(param, L"%ext%", extStr);

            param = BuildParameters(param, capturedContext);
            ExecuteProcess(command, param, workingDir, isSequentialBatch,
                           hideWindow);
        }
        return;
    }

    std::wstring parameters = BuildParameters(item.parameters, capturedContext);
    ExecuteProcess(command, parameters, workingDir, false, hideWindow);
}

// Synthesize an Alt+P or Alt+Shift+P shortcut cleanly while neutralizing held
// modifiers
static void SendExplorerPaneToggleShortcut(bool withShift) {
    std::vector<INPUT> inputs;
    inputs.reserve(10);

    auto pushKey = [&](WORD vk, DWORD flags) {
        INPUT in{};
        in.type = INPUT_KEYBOARD;
        in.ki.wVk = vk;
        in.ki.dwFlags = flags;
        inputs.push_back(in);
    };

    if (GetAsyncKeyState(VK_CONTROL) & 0x8000) {
        pushKey(VK_CONTROL, KEYEVENTF_KEYUP);
    }
    if (!withShift && (GetAsyncKeyState(VK_SHIFT) & 0x8000)) {
        pushKey(VK_SHIFT, KEYEVENTF_KEYUP);
    }

    pushKey(VK_MENU, 0);
    if (withShift) {
        pushKey(VK_SHIFT, 0);
    }
    pushKey('P', 0);
    pushKey('P', KEYEVENTF_KEYUP);
    if (withShift) {
        pushKey(VK_SHIFT, KEYEVENTF_KEYUP);
    }
    pushKey(VK_MENU, KEYEVENTF_KEYUP);

    SendInput(static_cast<UINT>(inputs.size()), inputs.data(), sizeof(INPUT));
}

// Handle toolbar button or menu item click and dispatch shell/process execution
// safely
static void OnActionInvoked(
    winrt::Microsoft::UI::Xaml::FrameworkElement const& elementForWindow,
    ActionItem const& item) {
    UiCallScope scope;
    if (item.command.empty() || g_unloading) {
        return;
    }

    HWND hWnd = GetExplorerWindowForElement(elementForWindow);
    std::wstring_view cmd = item.command;

    if (IsCommandMatch(cmd, L"Settings")) {
        OpenSettingsGui(hWnd);
        return;
    }

    if (IsCommandMatch(cmd, L"TogglePreview")) {
        SendExplorerPaneToggleShortcut(false);
        return;
    }

    if (IsCommandMatch(cmd, L"ToggleDetails")) {
        SendExplorerPaneToggleShortcut(true);
        return;
    }

    if (IsCommandMatch(cmd, L"FolderOptions")) {
        RunShellWorkOnWorkerThread([]() {
            ShellExecuteW(nullptr, L"open", L"control.exe", L"folders", nullptr,
                          SW_SHOWNORMAL);
        });
        return;
    }

    if (IsCommandMatch(cmd, L"OpenWith")) {
        ExplorerContext context = GetFullExplorerContext(hWnd);
        std::wstring targetPath;
        if (!context.selectedFilesOnly.empty()) {
            targetPath = context.selectedFilesOnly[0];
        } else if (!context.hasClassifiedSelection &&
                   !context.selectedPath.empty()) {
            targetPath = context.selectedPath;
        }

        if (!targetPath.empty()) {
            RunShellWorkOnWorkerThread([hWnd, targetPath]() {
                if (PathIsDirectoryW(targetPath.c_str()) == FALSE) {
                    OPENASINFO oai = {};
                    oai.pcszFile = targetPath.c_str();
                    oai.oaifInFlags = OAIF_EXEC | OAIF_ALLOW_REGISTRATION;
                    SHOpenWithDialog(hWnd, &oai);
                }
            });
        }
        return;
    }

    ExplorerContext context = GetFullExplorerContext(hWnd);
    context.shellView = nullptr;
    RunShellWorkOnWorkerThread(
        [hWnd, item, context]() { LaunchItemForWindow(hWnd, item, context); });
}

// ============================================================================
// Icon Extraction, Premultiplied Bitmap Decoding, PNG Encoder & Theme Caching
// ============================================================================

// Premultiplied BGRA pixel buffer decoded from HICON, HBITMAP, or shell
// factories
struct DecodedIcon {
    int width = 0;
    int height = 0;
    std::vector<uint8_t> pixels;
    bool empty() const { return pixels.empty(); }
};

static std::mutex g_iconCacheMutex;
static std::unordered_map<std::wstring, std::shared_ptr<DecodedIcon>>
    g_iconCache;

// Flush all cached decoded icon bitmaps under lock
static void ClearIconCache() {
    std::lock_guard<std::mutex> lock(g_iconCacheMutex);
    g_iconCache.clear();
}

// Follow WindowsApps AppExecLink reparse points (e.g. wt.exe) to their real
// binary
static std::wstring ResolveAppExecutionAlias(std::wstring const& path) {
    DWORD attributes = GetFileAttributesW(path.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES ||
        !(attributes & FILE_ATTRIBUTE_REPARSE_POINT)) {
        return path;
    }

    HANDLE hFile = CreateFileW(
        path.c_str(), FILE_READ_ATTRIBUTES,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
        OPEN_EXISTING,
        FILE_FLAG_OPEN_REPARSE_POINT | FILE_FLAG_BACKUP_SEMANTICS, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        return path;
    }

    struct AppExecLinkReparseBuffer {
        ULONG reparseTag;
        USHORT reparseDataLength;
        USHORT reserved;
        ULONG version;
        WCHAR stringList[1];
    };

    alignas(8) BYTE buffer[MAXIMUM_REPARSE_DATA_BUFFER_SIZE];
    DWORD bytesReturned = 0;
    BOOL succeeded =
        DeviceIoControl(hFile, FSCTL_GET_REPARSE_POINT, nullptr, 0, buffer,
                        sizeof(buffer), &bytesReturned, nullptr);
    CloseHandle(hFile);

    auto* reparse = reinterpret_cast<AppExecLinkReparseBuffer*>(buffer);
    if (!succeeded || bytesReturned < sizeof(AppExecLinkReparseBuffer) ||
        reparse->reparseTag != IO_REPARSE_TAG_APPEXECLINK) {
        return path;
    }

    const WCHAR* p = reparse->stringList;
    const WCHAR* end = reinterpret_cast<const WCHAR*>(buffer + bytesReturned);
    for (int i = 0; i < 3 && p < end; i++) {
        size_t length = wcsnlen(p, end - p);
        if (p + length >= end) {
            break;
        }
        if (i == 2) {
            return std::wstring(p, length);
        }
        p += length + 1;
    }

    return path;
}

// Extract the primary HICON from an executable command path
static HICON ExtractCommandIcon(std::wstring const& command) {
    std::wstring path = ResolveAppExecutionAlias(ResolveCommandPath(command));
    HICON hIcon = nullptr;
    if (ExtractIconExW(path.c_str(), 0, &hIcon, nullptr, 1) && hIcon) {
        return hIcon;
    }
    SHFILEINFOW fileInfo{};
    if (SHGetFileInfoW(path.c_str(), 0, &fileInfo, sizeof(fileInfo),
                       SHGFI_ICON | SHGFI_LARGEICON)) {
        return fileInfo.hIcon;
    }
    Wh_Log(L"Couldn't get an icon for %s (%s)", command.c_str(), path.c_str());
    return nullptr;
}

// Read top-down 32-bpp BGRA pixels out of a GDI HBITMAP
static bool ReadBitmapPixels(HBITMAP hBitmap, DecodedIcon* decoded) {
    if (!hBitmap || !decoded) {
        return false;
    }

    BITMAP bm{};
    if (!GetObject(hBitmap, sizeof(bm), &bm) || bm.bmWidth <= 0 ||
        bm.bmHeight <= 0 || bm.bmWidth > 512 || bm.bmHeight > 512) {
        return false;
    }

    int width = bm.bmWidth;
    int height = bm.bmHeight;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    std::vector<uint8_t> pixels(static_cast<size_t>(width) * height * 4);
    HDC hdc = CreateCompatibleDC(nullptr);
    if (!hdc) {
        return false;
    }

    bool succeeded = GetDIBits(hdc, hBitmap, 0, height, pixels.data(), &bmi,
                               DIB_RGB_COLORS) != 0;
    DeleteDC(hdc);

    if (!succeeded) {
        return false;
    }
    decoded->width = width;
    decoded->height = height;
    decoded->pixels = std::move(pixels);
    return true;
}

// Check whether a 32-bpp bitmap has an all-zero legacy GDI alpha channel
static bool HasNoAlphaChannel(std::vector<uint8_t> const& pixels) {
    for (size_t p = 3; p < pixels.size(); p += 4) {
        if (pixels[p]) {
            return false;
        }
    }
    return true;
}

// Force alpha bytes to 255 for opaque 24-bit GDI bitmaps lacking alpha data
static void MakeOpaque(std::vector<uint8_t>& pixels) {
    for (size_t p = 3; p < pixels.size(); p += 4) {
        pixels[p] = 255;
    }
}

// Premultiply RGB channels by alpha in place for straight-alpha 32-bpp buffers
static void PremultiplyAlpha(std::vector<uint8_t>& pixels) {
    for (size_t p = 0; p < pixels.size(); p += 4) {
        uint8_t alpha = pixels[p + 3];
        if (alpha != 255) {
            pixels[p] = static_cast<uint8_t>(pixels[p] * alpha / 255);
            pixels[p + 1] = static_cast<uint8_t>(pixels[p + 1] * alpha / 255);
            pixels[p + 2] = static_cast<uint8_t>(pixels[p + 2] * alpha / 255);
        }
    }
}

// Decode a monochrome AND/XOR mask HBITMAP into a premultiplied BGRA pixel
// buffer
static bool DecodeMonochromeIcon(HBITMAP hbmMask, DecodedIcon* decoded) {
    DecodedIcon mask;
    if (!ReadBitmapPixels(hbmMask, &mask) || mask.height % 2 != 0) {
        return false;
    }

    int width = mask.width;
    int height = mask.height / 2;

    DecodedIcon result;
    result.width = width;
    result.height = height;
    result.pixels.assign(static_cast<size_t>(width) * height * 4, 0);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            size_t andIndex = (static_cast<size_t>(y) * width + x) * 4;
            size_t xorIndex = (static_cast<size_t>(y + height) * width + x) * 4;
            if (mask.pixels[andIndex]) {
                continue;
            }
            uint8_t value = mask.pixels[xorIndex] ? 255 : 0;
            result.pixels[andIndex + 0] = value;
            result.pixels[andIndex + 1] = value;
            result.pixels[andIndex + 2] = value;
            result.pixels[andIndex + 3] = 255;
        }
    }

    *decoded = std::move(result);
    return true;
}

// Convert a Win32 HICON into premultiplied BGRA pixels for WinUI
// WriteableBitmap
static bool DecodeIcon(HICON hIcon, DecodedIcon* decoded) {
    ICONINFO iconInfo{};
    if (!GetIconInfo(hIcon, &iconInfo)) {
        return false;
    }

    bool succeeded = false;
    if (iconInfo.hbmColor) {
        if (ReadBitmapPixels(iconInfo.hbmColor, decoded)) {
            if (HasNoAlphaChannel(decoded->pixels)) {
                MakeOpaque(decoded->pixels);
            } else {
                PremultiplyAlpha(decoded->pixels);
            }
            succeeded = true;
        }
    } else if (iconInfo.hbmMask) {
        succeeded = DecodeMonochromeIcon(iconInfo.hbmMask, decoded);
    }

    if (iconInfo.hbmColor) {
        DeleteObject(iconInfo.hbmColor);
    }
    if (iconInfo.hbmMask) {
        DeleteObject(iconInfo.hbmMask);
    }
    return succeeded;
}

// Decode a Win32 HBITMAP (menu or shell factory) without double-premultiplying
// ARGB32 pixels
static bool DecodeMenuBitmap(HBITMAP hBitmap, DecodedIcon* decoded) {
    if (!ReadBitmapPixels(hBitmap, decoded)) {
        return false;
    }

    if (HasNoAlphaChannel(decoded->pixels)) {
        MakeOpaque(decoded->pixels);
        return true;
    }

    // Detect straight (unpremultiplied) alpha when any RGB channel exceeds its
    // alpha byte
    bool isStraightAlpha = false;
    for (size_t p = 0; p < decoded->pixels.size(); p += 4) {
        uint8_t a = decoded->pixels[p + 3];
        if (decoded->pixels[p] > a || decoded->pixels[p + 1] > a ||
            decoded->pixels[p + 2] > a) {
            isStraightAlpha = true;
            break;
        }
    }

    if (isStraightAlpha) {
        PremultiplyAlpha(decoded->pixels);
    }
    return true;
}

// Materialize a XAML WriteableBitmap ImageSource on the UI thread from BGRA
// pixels
static winrt::Microsoft::UI::Xaml::Media::ImageSource CreateImageSource(
    DecodedIcon const& decoded) try {
    if (decoded.empty()) {
        return nullptr;
    }
    winrt::Microsoft::UI::Xaml::Media::Imaging::WriteableBitmap bitmap(
        decoded.width, decoded.height);
    memcpy(bitmap.PixelBuffer().data(), decoded.pixels.data(),
           decoded.pixels.size());
    bitmap.Invalidate();
    return bitmap;
} catch (...) {
    Wh_Log(L"Error %08X", winrt::to_hresult().value);
    return nullptr;
}

// Normalize optional glyph prefixes (\uE7AC, uE7AC, U+E7AC, 0xE7AC, &#xE7AC;)
// to 4 hex digits
static bool TryExtractHexGlyphCode(std::wstring_view raw,
                                   unsigned long* outCode = nullptr) {
    while (!raw.empty() && iswspace(raw.front())) {
        raw.remove_prefix(1);
    }
    while (!raw.empty() && iswspace(raw.back())) {
        raw.remove_suffix(1);
    }
    if (raw.size() >= 4 && _wcsnicmp(raw.data(), L"&#x", 3) == 0 &&
        raw.back() == L';') {
        raw.remove_prefix(3);
        raw.remove_suffix(1);
    } else if (raw.size() >= 2 && (_wcsnicmp(raw.data(), L"\\u", 2) == 0 ||
                                   _wcsnicmp(raw.data(), L"u+", 2) == 0 ||
                                   _wcsnicmp(raw.data(), L"0x", 2) == 0)) {
        raw.remove_prefix(2);
    } else if (raw.size() == 5 &&
               (raw.front() == L'u' || raw.front() == L'U')) {
        raw.remove_prefix(1);
    }

    if (raw.empty() || raw.size() > 4) {
        return false;
    }
    for (WCHAR c : raw) {
        if (!iswxdigit(c)) {
            return false;
        }
    }
    std::wstring hexStr(raw);
    unsigned long parsed = wcstoul(hexStr.c_str(), nullptr, 16);
    if (parsed == 0 || parsed > 0xFFFF) {
        return false;
    }
    if (outCode) {
        *outCode = parsed;
    }
    return true;
}

// Parse a single literal glyph character or hex codepoint string (e.g. "E713"
// or "\uE7AC")
static std::wstring ParseGlyphSetting(PCWSTR glyphSetting) {
    if (!glyphSetting[0]) {
        return std::wstring();
    }
    if (!glyphSetting[1]) {
        return std::wstring(1, glyphSetting[0]);
    }
    unsigned long parsed = 0;
    if (TryExtractHexGlyphCode(glyphSetting, &parsed)) {
        return std::wstring(1, static_cast<WCHAR>(parsed));
    }
    Wh_Log(L"%s is not a glyph code point", glyphSetting);
    return std::wstring();
}

// Detect whether an icon setting string represents a file/shell path or
// executable name
static bool LooksLikeIconPath(std::wstring const& iconSetting) {
    if (iconSetting.empty() || TryExtractHexGlyphCode(iconSetting)) {
        return false;
    }
    if (iconSetting.front() == L'@' ||
        iconSetting.find(L'\\') != std::wstring::npos ||
        iconSetting.find(L'/') != std::wstring::npos ||
        iconSetting.find(L':') != std::wstring::npos) {
        return true;
    }

    std::wstring lower = ToLower(iconSetting);
    size_t comma = lower.rfind(L',');
    if (comma != std::wstring::npos) {
        lower.resize(comma);
    }

    return lower.ends_with(L".exe") || lower.ends_with(L".dll") ||
           lower.ends_with(L".ico") || lower.ends_with(L".png") ||
           lower.ends_with(L".jpg") || lower.ends_with(L".jpeg") ||
           lower.ends_with(L".bmp") || lower.ends_with(L".svg");
}

// Strip optional leading `@`, expand `%ENV%`, and split a trailing numeric
// `,index` suffix
static std::wstring NormalizeIconPathAndIndex(std::wstring const& rawPath,
                                              int* outIconIndex = nullptr) {
    std::wstring cleaned = TrimWhitespaceAndQuotes(rawPath);
    if (!cleaned.empty() && cleaned.front() == L'@') {
        cleaned = TrimWhitespaceAndQuotes(cleaned.substr(1));
    }

    std::wstring expanded = ExpandEnvVars(cleaned);
    int parsedIndex = 0;
    size_t comma = expanded.rfind(L',');
    if (comma != std::wstring::npos && comma + 1 < expanded.size()) {
        std::wstring idxPart =
            TrimWhitespaceAndQuotes(expanded.substr(comma + 1));
        bool isNumber = !idxPart.empty();
        for (size_t i = 0; i < idxPart.size(); i++) {
            WCHAR c = idxPart[i];
            if ((c < L'0' || c > L'9') && !(i == 0 && c == L'-')) {
                isNumber = false;
                break;
            }
        }
        if (isNumber) {
            parsedIndex = _wtoi(idxPart.c_str());
            expanded = TrimWhitespaceAndQuotes(expanded.substr(0, comma));
        }
    }

    if (outIconIndex) {
        *outIconIndex = parsedIndex;
    }
    return expanded;
}

// Try creating a WinUI ImageIcon directly for raster/vector image files (.png,
// .jpg, .bmp, .svg)
static winrt::Microsoft::UI::Xaml::Controls::IconElement
TryCreateDirectImageFileIcon(std::wstring const& rawPath) try {
    std::wstring expanded = NormalizeIconPathAndIndex(rawPath);
    std::wstring lower = ToLower(expanded);
    bool isSvg = lower.ends_with(L".svg");
    bool isRaster = lower.ends_with(L".png") || lower.ends_with(L".jpg") ||
                    lower.ends_with(L".jpeg") || lower.ends_with(L".bmp");
    if (!isSvg && !isRaster) {
        return nullptr;
    }

    if (!PathFileExistsW(expanded.c_str())) {
        return nullptr;
    }

    std::vector<WCHAR> urlBuf(expanded.size() * 3 + 64, L'\0');
    DWORD cchUrl = static_cast<DWORD>(urlBuf.size());
    if (FAILED(
            UrlCreateFromPathW(expanded.c_str(), urlBuf.data(), &cchUrl, 0))) {
        return nullptr;
    }

    winrt::Windows::Foundation::Uri uri(urlBuf.data());
    winrt::Microsoft::UI::Xaml::Controls::ImageIcon imageIcon;
    if (isSvg) {
        winrt::Microsoft::UI::Xaml::Media::Imaging::SvgImageSource svgSource(
            uri);
        imageIcon.Source(svgSource);
    } else {
        winrt::Microsoft::UI::Xaml::Media::Imaging::BitmapImage bmpImage(uri);
        imageIcon.Source(bmpImage);
    }
    return imageIcon;
} catch (...) {
    return nullptr;
}

// Extract an icon by negative resource ID directly via LoadLibraryExW (fixes
// ExtractIconExW -1)
static HICON LoadIconByNegativeResourceId(std::wstring const& modulePath,
                                          int negResourceId) {
    if (negResourceId >= 0 || negResourceId == INT_MIN) {
        return nullptr;
    }
    int resourceId = -negResourceId;
    if (resourceId <= 0 || resourceId > 0xFFFF) {
        return nullptr;
    }

    HMODULE hMod = LoadLibraryExW(
        modulePath.c_str(), nullptr,
        LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
    if (!hMod) {
        return nullptr;
    }

    HICON hIcon = static_cast<HICON>(
        LoadImageW(hMod, MAKEINTRESOURCEW(static_cast<WORD>(resourceId)),
                   IMAGE_ICON, 32, 32, LR_DEFAULTCOLOR));
    FreeLibrary(hMod);
    return hIcon;
}

// Load an HICON from a path with optional leading `@` and `,index` (supports
// negative IDs)
static HICON LoadIconFromPath(std::wstring const& iconPath) {
    int iconIndex = 0;
    std::wstring expanded = NormalizeIconPathAndIndex(iconPath, &iconIndex);
    expanded = ResolveAppExecutionAlias(ResolveCommandPath(expanded));

    if (iconIndex < 0) {
        if (HICON hResIcon =
                LoadIconByNegativeResourceId(expanded, iconIndex)) {
            return hResIcon;
        }
    }

    // Avoid passing -1 to ExtractIconExW where it returns icon count instead of
    // extracting
    if (iconIndex != -1) {
        HICON hIcon = nullptr;
        if (ExtractIconExW(expanded.c_str(), iconIndex, &hIcon, nullptr, 1) &&
            hIcon) {
            return hIcon;
        }
    }

    SHFILEINFOW fileInfo{};
    if (SHGetFileInfoW(expanded.c_str(), 0, &fileInfo, sizeof(fileInfo),
                       SHGFI_ICON | SHGFI_LARGEICON)) {
        return fileInfo.hIcon;
    }
    Wh_Log(L"Couldn't load an icon from %s", iconPath.c_str());
    return nullptr;
}

// Check if a string starts with the `shell:` virtual namespace prefix
static bool IsShellPath(std::wstring const& s) {
    return s.size() >= 6 && _wcsnicmp(s.c_str(), L"shell:", 6) == 0;
}

// Render UWP / Store `shell:AppsFolder\...` icons with clean alpha
// premultiplication
static bool DecodeShellPathIcon(std::wstring const& path,
                                DecodedIcon* decoded) {
    std::wstring expanded = ExpandEnvVars(path);
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (FAILED(
            SHParseDisplayName(expanded.c_str(), nullptr, &pidl, 0, nullptr)) ||
        !pidl) {
        Wh_Log(L"Couldn't parse shell path %s", path.c_str());
        return false;
    }

    winrt::com_ptr<IShellItemImageFactory> factory;
    HRESULT hr = SHCreateItemFromIDList(pidl, IID_PPV_ARGS(factory.put()));
    CoTaskMemFree(pidl);
    if (FAILED(hr) || !factory) {
        return false;
    }

    SIZE size = {32, 32};
    HBITMAP hBitmap = nullptr;
    hr = factory->GetImage(size, SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK,
                           &hBitmap);
    if (FAILED(hr) || !hBitmap) {
        return false;
    }

    bool succeeded = DecodeMenuBitmap(hBitmap, decoded);
    DeleteObject(hBitmap);
    return succeeded;
}

// Decode an icon from a path, shell URI, or target command executable
static std::shared_ptr<DecodedIcon> ResolveIcon(std::wstring const& iconSetting,
                                                std::wstring const& command) {
    auto decoded = std::make_shared<DecodedIcon>();
    bool isPath = !iconSetting.empty() && LooksLikeIconPath(iconSetting);
    if (isPath && IsShellPath(iconSetting)) {
        DecodeShellPathIcon(iconSetting, decoded.get());
        return decoded;
    }

    HICON hIcon = nullptr;
    if (isPath) {
        hIcon = LoadIconFromPath(iconSetting);
    } else if (iconSetting.empty() && !command.empty() &&
               !IsShellClsidCommand(command) && !IsInternalCommand(command)) {
        hIcon = ExtractCommandIcon(command);
    }

    if (hIcon) {
        DecodeIcon(hIcon, decoded.get());
        DestroyIcon(hIcon);
    }
    return decoded;
}

// Retrieve a decoded icon from the thread-safe cache or decode and store it on
// miss
static std::shared_ptr<DecodedIcon> GetIcon(std::wstring const& iconSetting,
                                            std::wstring const& command) {
    std::wstring key = iconSetting + L'\n' + command;
    {
        std::lock_guard<std::mutex> lock(g_iconCacheMutex);
        auto it = g_iconCache.find(key);
        if (it != g_iconCache.end()) {
            return it->second;
        }
    }

    auto decoded = ResolveIcon(iconSetting, command);
    std::lock_guard<std::mutex> lock(g_iconCacheMutex);
    return g_iconCache.insert_or_assign(std::move(key), std::move(decoded))
        .first->second;
}

// Zero-dependency IEEE CRC-32 for PNG chunk checksums
static uint32_t ComputeCrc32(const uint8_t* data, size_t len) {
    uint32_t crc = 0xFFFFFFFFu;
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int b = 0; b < 8; b++) {
            crc = (crc & 1u) ? ((crc >> 1) ^ 0xEDB88320u) : (crc >> 1);
        }
    }
    return crc ^ 0xFFFFFFFFu;
}

// Encode a DecodedIcon (premultiplied BGRA) into a standard RGBA PNG for the
// GUI preview
static bool EncodeDecodedIconToPng(DecodedIcon const& icon,
                                   std::vector<uint8_t>& outPng) {
    if (icon.empty() || icon.width <= 0 || icon.height <= 0) {
        return false;
    }

    auto appendBe32 = [](std::vector<uint8_t>& dst, uint32_t v) {
        dst.push_back(static_cast<uint8_t>((v >> 24) & 0xFF));
        dst.push_back(static_cast<uint8_t>((v >> 16) & 0xFF));
        dst.push_back(static_cast<uint8_t>((v >> 8) & 0xFF));
        dst.push_back(static_cast<uint8_t>(v & 0xFF));
    };

    auto appendChunk = [&](std::vector<uint8_t>& dst, const char type[4],
                           const uint8_t* data, size_t len) {
        appendBe32(dst, static_cast<uint32_t>(len));
        size_t crcStart = dst.size();
        dst.insert(dst.end(), reinterpret_cast<const uint8_t*>(type),
                   reinterpret_cast<const uint8_t*>(type) + 4);
        if (data && len > 0) {
            dst.insert(dst.end(), data, data + len);
        }
        uint32_t crc =
            ComputeCrc32(dst.data() + crcStart, dst.size() - crcStart);
        appendBe32(dst, crc);
    };

    const size_t w = static_cast<size_t>(icon.width);
    const size_t h = static_cast<size_t>(icon.height);
    std::vector<uint8_t> raw;
    raw.reserve(h * (1 + w * 4));

    for (size_t y = 0; y < h; y++) {
        raw.push_back(0x00);  // PNG filter type 0 (None)
        for (size_t x = 0; x < w; x++) {
            size_t idx = (y * w + x) * 4;
            uint8_t b = icon.pixels[idx + 0];
            uint8_t g = icon.pixels[idx + 1];
            uint8_t r = icon.pixels[idx + 2];
            uint8_t a = icon.pixels[idx + 3];
            if (a > 0 && a < 255) {
                r = static_cast<uint8_t>(
                    std::min<unsigned int>(255u, (r * 255u + a / 2u) / a));
                g = static_cast<uint8_t>(
                    std::min<unsigned int>(255u, (g * 255u + a / 2u) / a));
                b = static_cast<uint8_t>(
                    std::min<unsigned int>(255u, (b * 255u + a / 2u) / a));
            }
            raw.push_back(r);
            raw.push_back(g);
            raw.push_back(b);
            raw.push_back(a);
        }
    }

    // Wrap raw scanlines in valid zlib stored blocks (no external zlib
    // dependency)
    std::vector<uint8_t> zbuf;
    zbuf.reserve(raw.size() + 32);
    zbuf.push_back(0x78);
    zbuf.push_back(0x01);

    size_t offset = 0;
    while (offset < raw.size()) {
        size_t chunkLen = std::min<size_t>(65535, raw.size() - offset);
        bool isFinal = (offset + chunkLen == raw.size());
        zbuf.push_back(isFinal ? 0x01 : 0x00);
        uint16_t len16 = static_cast<uint16_t>(chunkLen);
        uint16_t nlen16 = static_cast<uint16_t>(~len16);
        zbuf.push_back(static_cast<uint8_t>(len16 & 0xFF));
        zbuf.push_back(static_cast<uint8_t>((len16 >> 8) & 0xFF));
        zbuf.push_back(static_cast<uint8_t>(nlen16 & 0xFF));
        zbuf.push_back(static_cast<uint8_t>((nlen16 >> 8) & 0xFF));
        zbuf.insert(zbuf.end(), raw.begin() + offset,
                    raw.begin() + offset + chunkLen);
        offset += chunkLen;
    }

    uint32_t s1 = 1;
    uint32_t s2 = 0;
    for (uint8_t byteVal : raw) {
        s1 = (s1 + byteVal) % 65521u;
        s2 = (s2 + s1) % 65521u;
    }
    appendBe32(zbuf, (s2 << 16) | s1);

    outPng.clear();
    outPng.reserve(zbuf.size() + 64);
    static constexpr uint8_t kPngSig[8] = {0x89, 'P',  'N',  'G',
                                           0x0D, 0x0A, 0x1A, 0x0A};
    outPng.insert(outPng.end(), kPngSig, kPngSig + 8);

    std::vector<uint8_t> ihdr;
    ihdr.reserve(13);
    appendBe32(ihdr, static_cast<uint32_t>(w));
    appendBe32(ihdr, static_cast<uint32_t>(h));
    ihdr.push_back(8);  // 8-bit channels
    ihdr.push_back(6);  // RGBA
    ihdr.push_back(0);
    ihdr.push_back(0);
    ihdr.push_back(0);

    appendChunk(outPng, "IHDR", ihdr.data(), ihdr.size());
    appendChunk(outPng, "IDAT", zbuf.data(), zbuf.size());
    appendChunk(outPng, "IEND", nullptr, 0);
    return true;
}

// Read up to maxBytes from a local file into memory safely
static bool TryReadFileBytesLimited(std::wstring const& filePath,
                                    size_t maxBytes,
                                    std::vector<uint8_t>& outBytes) {
    HANDLE hFile = CreateFileW(filePath.c_str(), GENERIC_READ,
                               FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                               OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        return false;
    }

    LARGE_INTEGER fileSize{};
    bool ok = false;
    if (GetFileSizeEx(hFile, &fileSize) && fileSize.QuadPart > 0 &&
        static_cast<uint64_t>(fileSize.QuadPart) <= maxBytes) {
        outBytes.resize(static_cast<size_t>(fileSize.QuadPart));
        DWORD totalRead = 0;
        while (totalRead < outBytes.size()) {
            DWORD chunk = 0;
            if (!ReadFile(hFile, outBytes.data() + totalRead,
                          static_cast<DWORD>(outBytes.size() - totalRead),
                          &chunk, nullptr) ||
                chunk == 0) {
                break;
            }
            totalRead += chunk;
        }
        ok = (totalRead == outBytes.size());
        if (!ok) {
            outBytes.clear();
        }
    }

    CloseHandle(hFile);
    return ok;
}

// Construct a Segoe Fluent Icons FontIcon element for a Unicode glyph string
static winrt::Microsoft::UI::Xaml::Controls::IconElement CreateGlyphIcon(
    PCWSTR glyph) {
    winrt::Microsoft::UI::Xaml::Controls::FontIcon fontIcon;
    fontIcon.FontFamily(
        winrt::Microsoft::UI::Xaml::Media::FontFamily(L"Segoe Fluent Icons"));
    fontIcon.Glyph(glyph);
    return fontIcon;
}

// Determine whether dark mode is active using XAML ActualTheme or registry
// fallback
static bool IsDarkThemeActive(
    winrt::Microsoft::UI::Xaml::ElementTheme actualTheme =
        winrt::Microsoft::UI::Xaml::ElementTheme::Default) {
    if (actualTheme == winrt::Microsoft::UI::Xaml::ElementTheme::Dark) {
        return true;
    }
    if (actualTheme == winrt::Microsoft::UI::Xaml::ElementTheme::Light) {
        return false;
    }
    DWORD useLightTheme = 1;
    DWORD size = sizeof(useLightTheme);
    RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &useLightTheme, &size);
    return useLightTheme == 0;
}

// Select the Light or Dark half of a `LightIcon | DarkIcon` configuration
// string
static std::wstring ResolveThemedIconString(
    const std::wstring& rawSetting,
    winrt::Microsoft::UI::Xaml::ElementTheme theme) {
    size_t pipePos = rawSetting.find(L'|');
    if (pipePos == std::wstring::npos) {
        return TrimWhitespaceAndQuotes(rawSetting);
    }

    std::wstring lightTheme =
        TrimWhitespaceAndQuotes(rawSetting.substr(0, pipePos));
    std::wstring darkTheme =
        TrimWhitespaceAndQuotes(rawSetting.substr(pipePos + 1));

    if (lightTheme.empty()) {
        lightTheme = darkTheme;
    }
    if (darkTheme.empty()) {
        darkTheme = lightTheme;
    }

    return IsDarkThemeActive(theme) ? darkTheme : lightTheme;
}

// Resolve an icon to PNG/SVG/raster bytes for the local Settings GUI preview
// endpoint
static bool TryResolveIconHttpBytes(std::wstring const& rawIconSetting,
                                    std::wstring const& command,
                                    bool isDark,
                                    std::vector<uint8_t>& outBytes,
                                    std::string& outContentType) {
    auto theme = isDark ? winrt::Microsoft::UI::Xaml::ElementTheme::Dark
                        : winrt::Microsoft::UI::Xaml::ElementTheme::Light;
    std::wstring effectiveSetting =
        ResolveThemedIconString(rawIconSetting, theme);
    bool isPath =
        !effectiveSetting.empty() && LooksLikeIconPath(effectiveSetting);

    if (isPath) {
        std::wstring expanded = NormalizeIconPathAndIndex(effectiveSetting);
        std::wstring lower = ToLower(expanded);
        const char* directMime = nullptr;
        if (lower.ends_with(L".svg")) {
            directMime = "image/svg+xml";
        } else if (lower.ends_with(L".png")) {
            directMime = "image/png";
        } else if (lower.ends_with(L".jpg") || lower.ends_with(L".jpeg")) {
            directMime = "image/jpeg";
        } else if (lower.ends_with(L".bmp")) {
            directMime = "image/bmp";
        }

        if (directMime &&
            TryReadFileBytesLimited(expanded, 2 * 1024 * 1024, outBytes)) {
            outContentType = directMime;
            return true;
        }
    }

    if (isPath || (effectiveSetting.empty() && !IsShellClsidCommand(command) &&
                   !IsInternalCommand(command))) {
        auto decoded = GetIcon(effectiveSetting, command);
        if (decoded && !decoded->empty() &&
            EncodeDecodedIconToPng(*decoded, outBytes)) {
            outContentType = "image/png";
            return true;
        }
    }
    return false;
}

// Build an ImageIcon or FontIcon for an item, returning nullptr if neither
// resolves
static winrt::Microsoft::UI::Xaml::Controls::IconElement TryCreateIconElement(
    std::wstring const& iconSetting,
    std::wstring const& command,
    winrt::Microsoft::UI::Xaml::ElementTheme theme =
        winrt::Microsoft::UI::Xaml::ElementTheme::Default) {
    std::wstring effectiveSetting = ResolveThemedIconString(iconSetting, theme);

    bool isPath =
        !effectiveSetting.empty() && LooksLikeIconPath(effectiveSetting);
    if (isPath) {
        if (auto directImg = TryCreateDirectImageFileIcon(effectiveSetting)) {
            return directImg;
        }
    }

    if (isPath || (effectiveSetting.empty() && !IsShellClsidCommand(command) &&
                   !IsInternalCommand(command))) {
        if (auto source =
                CreateImageSource(*GetIcon(effectiveSetting, command))) {
            winrt::Microsoft::UI::Xaml::Controls::ImageIcon imageIcon;
            imageIcon.Source(source);
            return imageIcon;
        }
    }

    std::wstring glyph;
    if (!isPath) {
        glyph = ParseGlyphSetting(effectiveSetting.c_str());
    }
    if (glyph.empty()) {
        return nullptr;
    }
    return CreateGlyphIcon(glyph.c_str());
}

// Create an icon element for a toolbar button with fallback to a default Fluent
// glyph
static winrt::Microsoft::UI::Xaml::Controls::IconElement MakeCommandButtonIcon(
    ActionItem const& item,
    winrt::Microsoft::UI::Xaml::ElementTheme theme) {
    if (item.hideIcon) {
        return nullptr;
    }

    PCWSTR defaultGlyph = L"\uE783";
    std::wstring_view cmd = item.command;

    if (IsCommandMatch(cmd, L"Settings")) {
        defaultGlyph = L"\uE713";
    } else if (IsCommandMatch(cmd, L"OpenWith")) {
        defaultGlyph = L"\uE7AC";
    } else if (IsCommandMatch(cmd, L"TogglePreview")) {
        defaultGlyph = L"\uE8A1";
    } else if (IsCommandMatch(cmd, L"ToggleDetails")) {
        defaultGlyph = L"\uE9F9";
    } else if (IsCommandMatch(cmd, L"FolderOptions")) {
        defaultGlyph = L"\uE713";
    } else if (IsShellClsidCommand(cmd)) {
        defaultGlyph = L"\uE7B8";
    }

    if (auto icon = TryCreateIconElement(item.icon, item.command, theme)) {
        return icon;
    }
    return CreateGlyphIcon(defaultGlyph);
}

// ============================================================================
// Standalone Native Shell Extension Host (IContextMenu & IExplorerCommand)
// ============================================================================

// Keeps COM shell extension state and HMENU alive safely on the UI STA thread
// until closed
struct HostedShellMenuSession {
    HWND hExplorerWnd = nullptr;
    std::wstring folderPath;
    UniquePidl folderPidl;
    winrt::com_ptr<IDataObject> dataObject;
    winrt::com_ptr<IShellItemArray> shellItems;
    winrt::com_ptr<IContextMenu> contextMenu;
    winrt::com_ptr<IContextMenu2> contextMenu2;
    winrt::com_ptr<IContextMenu3> contextMenu3;
    HMENU hMenu = nullptr;
    std::vector<winrt::com_ptr<IExplorerCommand>> explorerCommands;
    std::vector<winrt::com_ptr<IObjectWithSite>> sitedObjects;
    bool cleanedUp = false;

    // Reset only the classic IContextMenu fields when falling back to
    // IExplorerCommand
    void ResetContextMenuState() {
        if (hMenu) {
            DestroyMenu(hMenu);
            hMenu = nullptr;
        }
        contextMenu3 = nullptr;
        contextMenu2 = nullptr;
        contextMenu = nullptr;
    }

    // Release sites, destroy HMENU, and drop all COM interfaces
    // deterministically
    void Cleanup() {
        if (cleanedUp) {
            return;
        }
        cleanedUp = true;

        for (auto& sited : sitedObjects) {
            if (sited) {
                try {
                    sited->SetSite(nullptr);
                } catch (...) {
                }
            }
        }
        sitedObjects.clear();
        explorerCommands.clear();

        ResetContextMenuState();
        shellItems = nullptr;
        dataObject = nullptr;
        folderPidl.reset();
    }

    ~HostedShellMenuSession() { Cleanup(); }
};

// Verify that an HBITMAP from MENUITEMINFOW is a real GDI handle and not an
// HBMMENU_* sentinel
static bool IsRealMenuBitmap(HBITMAP hbmp) {
    if (!hbmp) {
        return false;
    }
    ULONG_PTR raw = reinterpret_cast<ULONG_PTR>(hbmp);
    if (hbmp == HBMMENU_CALLBACK || raw <= 16) {
        return false;
    }
    return true;
}

// Convert a wide filesystem path to ANSI for legacy shell extensions reading
// lpDirectory
static std::string WideToAnsi(std::wstring const& wide) {
    if (wide.empty()) {
        return {};
    }
    int len = WideCharToMultiByte(CP_ACP, 0, wide.c_str(),
                                  static_cast<int>(wide.size()), nullptr, 0,
                                  nullptr, nullptr);
    if (len <= 0) {
        return {};
    }
    std::string ansi(static_cast<size_t>(len), '\0');
    WideCharToMultiByte(CP_ACP, 0, wide.c_str(), static_cast<int>(wide.size()),
                        ansi.data(), len, nullptr, nullptr);
    return ansi;
}

// Schedule IContextMenu::InvokeCommand on the UI STA thread after the flyout
// finishes closing
static void ScheduleContextMenuInvocation(
    std::shared_ptr<HostedShellMenuSession> session,
    UINT cmdId) {
    if (!session || !session->contextMenu || cmdId < kShellMenuCmdFirst ||
        g_unloading) {
        return;
    }

    POINT pt{};
    GetCursorPos(&pt);

    auto invokeWork = [session = std::move(session), cmdId, pt]() {
        UiCallScope scope;
        if (g_unloading || !session || !session->contextMenu) {
            return;
        }

        UINT cmdOffset = cmdId - kShellMenuCmdFirst;
        std::string ansiDir = WideToAnsi(session->folderPath);
        HWND invokeHwnd =
            (session->hExplorerWnd && IsWindow(session->hExplorerWnd))
                ? session->hExplorerWnd
                : nullptr;

        CMINVOKECOMMANDINFOEX ici{};
        ici.cbSize = sizeof(ici);
        ici.fMask = CMIC_MASK_UNICODE | CMIC_MASK_PTINVOKE;
        ici.hwnd = invokeHwnd;
        ici.lpVerb = MAKEINTRESOURCEA(cmdOffset);
        ici.lpVerbW = MAKEINTRESOURCEW(cmdOffset);
        ici.lpDirectory = ansiDir.empty() ? nullptr : ansiDir.c_str();
        ici.lpDirectoryW =
            session->folderPath.empty() ? nullptr : session->folderPath.c_str();
        ici.nShow = SW_SHOWNORMAL;
        ici.ptInvoke = pt;

        HRESULT hr = session->contextMenu->InvokeCommand(
            reinterpret_cast<CMINVOKECOMMANDINFO*>(&ici));
        if (FAILED(hr) && hr != HRESULT_FROM_WIN32(ERROR_CANCELLED)) {
            Wh_Log(L"IContextMenu::InvokeCommand failed for offset %u: %08X",
                   cmdOffset, static_cast<unsigned int>(hr));
        }
    };

    if (auto dispatcher = winrt::Microsoft::UI::Dispatching::DispatcherQueue::
            GetForCurrentThread()) {
        auto pending = std::make_shared<PendingDispatchScope>();
        if (dispatcher.TryEnqueue([invokeWork = std::move(invokeWork),
                                   pending]() mutable { invokeWork(); })) {
            return;
        }
    }
    invokeWork();
}

// Schedule IExplorerCommand::Invoke on the UI STA thread after the flyout
// finishes closing
static void ScheduleExplorerCommandInvocation(
    std::shared_ptr<HostedShellMenuSession> session,
    winrt::com_ptr<IExplorerCommand> command) {
    if (!session || !command || g_unloading) {
        return;
    }

    auto invokeWork = [session = std::move(session),
                       command = std::move(command)]() {
        UiCallScope scope;
        if (g_unloading || !session || !command) {
            return;
        }

        HRESULT hr = command->Invoke(session->shellItems.get(), nullptr);
        if (FAILED(hr) && hr != HRESULT_FROM_WIN32(ERROR_CANCELLED)) {
            Wh_Log(L"IExplorerCommand::Invoke failed: %08X",
                   static_cast<unsigned int>(hr));
        }
    };

    if (auto dispatcher = winrt::Microsoft::UI::Dispatching::DispatcherQueue::
            GetForCurrentThread()) {
        auto pending = std::make_shared<PendingDispatchScope>();
        if (dispatcher.TryEnqueue([invokeWork = std::move(invokeWork),
                                   pending]() mutable { invokeWork(); })) {
            return;
        }
    }
    invokeWork();
}

// Query IExplorerCommand::GetState with E_PENDING slow-retry and E_NOTIMPL
// fallback
static EXPCMDSTATE QueryExplorerCommandState(IExplorerCommand* cmd,
                                             IShellItemArray* items) {
    if (!cmd) {
        return ECS_HIDDEN;
    }
    EXPCMDSTATE state = ECS_ENABLED;
    HRESULT hr = cmd->GetState(items, FALSE, &state);
    if (hr == E_PENDING) {
        hr = cmd->GetState(items, TRUE, &state);
    }
    if (hr == E_NOTIMPL) {
        return ECS_ENABLED;
    }
    if (FAILED(hr)) {
        return ECS_HIDDEN;
    }
    return state;
}

// Notify IContextMenu2/3 of WM_INITMENUPOPUP so lazy submenus populate before
// inspection
static void InitializeNativeSubMenu(HostedShellMenuSession const& session,
                                    HMENU hSubMenu,
                                    UINT position) {
    if (!hSubMenu) {
        return;
    }
    if (session.contextMenu3) {
        LRESULT lres = 0;
        session.contextMenu3->HandleMenuMsg2(
            WM_INITMENUPOPUP, reinterpret_cast<WPARAM>(hSubMenu),
            MAKELPARAM(position, FALSE), &lres);
    } else if (session.contextMenu2) {
        session.contextMenu2->HandleMenuMsg(WM_INITMENUPOPUP,
                                            reinterpret_cast<WPARAM>(hSubMenu),
                                            MAKELPARAM(position, FALSE));
    }
}

// Detect whether a root HMENU contains only a single cascading popup (e.g.
// "WinRAR >") to unwrap
static HMENU FindSingleUnwrappableSubMenu(HostedShellMenuSession const& session,
                                          HMENU hRootMenu) {
    int itemCount = GetMenuItemCount(hRootMenu);
    if (itemCount <= 0) {
        return nullptr;
    }

    HMENU candidate = nullptr;
    UINT candidatePos = 0;
    int nonSeparatorCount = 0;

    for (int i = 0; i < itemCount; i++) {
        MENUITEMINFOW mii{};
        mii.cbSize = sizeof(mii);
        mii.fMask = MIIM_FTYPE | MIIM_SUBMENU;
        if (!GetMenuItemInfoW(hRootMenu, static_cast<UINT>(i), TRUE, &mii)) {
            continue;
        }
        if (mii.fType & MFT_SEPARATOR) {
            continue;
        }
        nonSeparatorCount++;
        if (nonSeparatorCount > 1) {
            return nullptr;
        }
        candidate = mii.hSubMenu;
        candidatePos = static_cast<UINT>(i);
    }

    if (nonSeparatorCount == 1 && candidate) {
        InitializeNativeSubMenu(session, candidate, candidatePos);
        return candidate;
    }
    return nullptr;
}

// Read the full menu item text from an HMENU entry without fixed-buffer
// truncation
static std::wstring ReadNativeMenuItemText(HMENU hMenu, UINT pos) {
    MENUITEMINFOW mii{};
    mii.cbSize = sizeof(mii);
    mii.fMask = MIIM_STRING;
    mii.dwTypeData = nullptr;
    if (!GetMenuItemInfoW(hMenu, pos, TRUE, &mii) || mii.cch == 0) {
        return L"";
    }

    std::wstring text(mii.cch + 1, L'\0');
    mii.cch = static_cast<UINT>(text.size());
    mii.dwTypeData = text.data();
    if (!GetMenuItemInfoW(hMenu, pos, TRUE, &mii)) {
        return L"";
    }
    text.resize(mii.cch);
    return StripMenuMnemonics(text);
}

// Build a WinUI ImageIcon from a real GDI HBITMAP attached to a native menu
// entry
static winrt::Microsoft::UI::Xaml::Controls::IconElement
CreateIconFromMenuBitmap(HBITMAP hbmp) {
    if (!IsRealMenuBitmap(hbmp)) {
        return nullptr;
    }
    DecodedIcon decoded;
    if (!DecodeMenuBitmap(hbmp, &decoded)) {
        return nullptr;
    }
    if (auto source = CreateImageSource(decoded)) {
        winrt::Microsoft::UI::Xaml::Controls::ImageIcon imageIcon;
        imageIcon.Source(source);
        return imageIcon;
    }
    return nullptr;
}

// Build a MenuFlyoutItem or ToggleMenuFlyoutItem for a leaf IExplorerCommand
static winrt::Microsoft::UI::Xaml::Controls::MenuFlyoutItem
CreateExplorerCommandLeafItem(
    std::shared_ptr<HostedShellMenuSession> const& session,
    winrt::com_ptr<IExplorerCommand> const& cmd,
    std::wstring const& fullTitle,
    EXPCMDSTATE state,
    winrt::Microsoft::UI::Xaml::Controls::IconElement const& icon) {
    std::wstring clampedTitle =
        TruncateWithEllipsis(fullTitle, kMaxMenuItemLabelLength);
    bool isDisabled = (state & ECS_DISABLED) != 0;
    bool isChecked = (state & ECS_CHECKED) != 0;

    winrt::Microsoft::UI::Xaml::Controls::MenuFlyoutItem menuItem{nullptr};
    if (isChecked) {
        winrt::Microsoft::UI::Xaml::Controls::ToggleMenuFlyoutItem toggleItem;
        toggleItem.IsChecked(true);
        menuItem = toggleItem;
    } else {
        menuItem = winrt::Microsoft::UI::Xaml::Controls::MenuFlyoutItem();
    }

    menuItem.Text(clampedTitle.c_str());
    menuItem.IsEnabled(!isDisabled);
    if (clampedTitle != fullTitle) {
        winrt::Microsoft::UI::Xaml::Controls::ToolTipService::SetToolTip(
            menuItem, winrt::box_value(winrt::hstring{fullTitle}));
    }
    if (icon) {
        menuItem.Icon(icon);
    }

    session->explorerCommands.push_back(cmd);
    TrackRevoker(
        menuItem,
        menuItem.Click(
            winrt::auto_revoke,
            [session, cmd](winrt::Windows::Foundation::IInspectable const&,
                           winrt::Microsoft::UI::Xaml::RoutedEventArgs const&) {
                UiCallScope scope;
                if (!g_unloading) {
                    ScheduleExplorerCommandInvocation(session, cmd);
                }
            }));

    return menuItem;
}

// Convert a Win32 HMENU populated by IContextMenu recursively into WinUI
// MenuFlyout items
static size_t AppendNativeHMenuToFlyout(
    HMENU hMenu,
    std::shared_ptr<HostedShellMenuSession> const& session,
    winrt::Windows::Foundation::Collections::IVector<
        winrt::Microsoft::UI::Xaml::Controls::MenuFlyoutItemBase> const& target,
    size_t depth,
    size_t& totalAppended) {
    if (!hMenu || depth >= kMaxMenuHierarchyDepth) {
        return 0;
    }

    int itemCount = GetMenuItemCount(hMenu);
    if (itemCount <= 0) {
        return 0;
    }

    size_t addedHere = 0;
    bool pendingSeparator = false;

    for (int i = 0; i < itemCount && totalAppended < kMaxShellMenuItems; i++) {
        UINT pos = static_cast<UINT>(i);
        MENUITEMINFOW mii{};
        mii.cbSize = sizeof(mii);
        mii.fMask =
            MIIM_FTYPE | MIIM_ID | MIIM_SUBMENU | MIIM_STATE | MIIM_BITMAP;
        if (!GetMenuItemInfoW(hMenu, pos, TRUE, &mii)) {
            continue;
        }

        if (mii.fType & MFT_SEPARATOR) {
            if (addedHere > 0) {
                pendingSeparator = true;
            }
            continue;
        }

        std::wstring fullText = ReadNativeMenuItemText(hMenu, pos);
        if (fullText.empty()) {
            continue;
        }

        std::wstring clampedText =
            TruncateWithEllipsis(fullText, kMaxMenuItemLabelLength);
        bool isDisabled = (mii.fState & (MFS_DISABLED | MFS_GRAYED)) != 0;
        bool isChecked = (mii.fState & MFS_CHECKED) != 0;

        if (mii.hSubMenu) {
            InitializeNativeSubMenu(*session, mii.hSubMenu, pos);
            winrt::Microsoft::UI::Xaml::Controls::MenuFlyoutSubItem subMenu;
            subMenu.Text(clampedText.c_str());
            subMenu.IsEnabled(!isDisabled);
            if (clampedText != fullText) {
                winrt::Microsoft::UI::Xaml::Controls::ToolTipService::
                    SetToolTip(subMenu,
                               winrt::box_value(winrt::hstring{fullText}));
            }
            if (auto icon = CreateIconFromMenuBitmap(mii.hbmpItem)) {
                subMenu.Icon(icon);
            }

            size_t childCount = AppendNativeHMenuToFlyout(
                mii.hSubMenu, session, subMenu.Items(), depth + 1,
                totalAppended);
            if (childCount == 0) {
                continue;
            }

            if (pendingSeparator) {
                target.Append(winrt::Microsoft::UI::Xaml::Controls::
                                  MenuFlyoutSeparator());
                pendingSeparator = false;
            }
            target.Append(subMenu);
            addedHere++;
            totalAppended++;
            continue;
        }

        if (mii.wID < kShellMenuCmdFirst || mii.wID > kShellMenuCmdLast) {
            continue;
        }

        if (pendingSeparator) {
            target.Append(
                winrt::Microsoft::UI::Xaml::Controls::MenuFlyoutSeparator());
            pendingSeparator = false;
        }

        winrt::Microsoft::UI::Xaml::Controls::MenuFlyoutItem menuItem{nullptr};
        if (isChecked) {
            winrt::Microsoft::UI::Xaml::Controls::ToggleMenuFlyoutItem
                toggleItem;
            toggleItem.IsChecked(true);
            menuItem = toggleItem;
        } else {
            menuItem = winrt::Microsoft::UI::Xaml::Controls::MenuFlyoutItem();
        }

        menuItem.Text(clampedText.c_str());
        menuItem.IsEnabled(!isDisabled);
        if (clampedText != fullText) {
            winrt::Microsoft::UI::Xaml::Controls::ToolTipService::SetToolTip(
                menuItem, winrt::box_value(winrt::hstring{fullText}));
        }
        if (auto icon = CreateIconFromMenuBitmap(mii.hbmpItem)) {
            menuItem.Icon(icon);
        }

        UINT cmdId = mii.wID;
        TrackRevoker(
            menuItem,
            menuItem.Click(
                winrt::auto_revoke,
                [session, cmdId](
                    winrt::Windows::Foundation::IInspectable const&,
                    winrt::Microsoft::UI::Xaml::RoutedEventArgs const&) {
                    UiCallScope scope;
                    if (!g_unloading) {
                        ScheduleContextMenuInvocation(session, cmdId);
                    }
                }));

        target.Append(menuItem);
        addedHere++;
        totalAppended++;
    }

    return addedHere;
}

// Convert a Windows 11 IExplorerCommand enumerator recursively into WinUI
// MenuFlyout items
static size_t AppendExplorerCommandsToFlyout(
    IEnumExplorerCommand* enumerator,
    std::shared_ptr<HostedShellMenuSession> const& session,
    winrt::Windows::Foundation::Collections::IVector<
        winrt::Microsoft::UI::Xaml::Controls::MenuFlyoutItemBase> const& target,
    winrt::Microsoft::UI::Xaml::ElementTheme theme,
    size_t depth,
    size_t& totalAppended) {
    if (!enumerator || !session || depth >= kMaxMenuHierarchyDepth) {
        return 0;
    }

    size_t addedHere = 0;
    bool pendingSeparator = false;

    while (totalAppended < kMaxShellMenuItems) {
        winrt::com_ptr<IExplorerCommand> cmd;
        ULONG fetched = 0;
        HRESULT hr = enumerator->Next(1, cmd.put(), &fetched);
        if (FAILED(hr) || fetched == 0 || !cmd) {
            break;
        }

        EXPCMDFLAGS flags = ECF_DEFAULT;
        cmd->GetFlags(&flags);
        if (flags & ECF_ISSEPARATOR) {
            if (addedHere > 0) {
                pendingSeparator = true;
            }
            continue;
        }

        EXPCMDSTATE state =
            QueryExplorerCommandState(cmd.get(), session->shellItems.get());
        if (state & ECS_HIDDEN) {
            continue;
        }

        PWSTR rawTitle = nullptr;
        std::wstring fullTitle;
        if (SUCCEEDED(cmd->GetTitle(session->shellItems.get(), &rawTitle)) &&
            rawTitle) {
            fullTitle = StripMenuMnemonics(rawTitle);
            CoTaskMemFree(rawTitle);
        }
        if (fullTitle.empty()) {
            continue;
        }

        winrt::Microsoft::UI::Xaml::Controls::IconElement icon{nullptr};
        PWSTR rawIcon = nullptr;
        if (SUCCEEDED(cmd->GetIcon(session->shellItems.get(), &rawIcon)) &&
            rawIcon) {
            icon = TryCreateIconElement(rawIcon, L"", theme);
            CoTaskMemFree(rawIcon);
        }

        winrt::com_ptr<IEnumExplorerCommand> subEnum;
        if ((flags & ECF_HASSUBCOMMANDS) &&
            SUCCEEDED(cmd->EnumSubCommands(subEnum.put())) && subEnum) {
            std::wstring clampedTitle =
                TruncateWithEllipsis(fullTitle, kMaxMenuItemLabelLength);
            winrt::Microsoft::UI::Xaml::Controls::MenuFlyoutSubItem subMenu;
            subMenu.Text(clampedTitle.c_str());
            subMenu.IsEnabled((state & ECS_DISABLED) == 0);
            if (clampedTitle != fullTitle) {
                winrt::Microsoft::UI::Xaml::Controls::ToolTipService::
                    SetToolTip(subMenu,
                               winrt::box_value(winrt::hstring{fullTitle}));
            }
            if (icon) {
                subMenu.Icon(icon);
            }

            size_t childCount = AppendExplorerCommandsToFlyout(
                subEnum.get(), session, subMenu.Items(), theme, depth + 1,
                totalAppended);
            if (childCount == 0) {
                continue;
            }

            if (pendingSeparator) {
                target.Append(winrt::Microsoft::UI::Xaml::Controls::
                                  MenuFlyoutSeparator());
                pendingSeparator = false;
            }
            session->explorerCommands.push_back(cmd);
            target.Append(subMenu);
            addedHere++;
            totalAppended++;
            continue;
        }

        if (pendingSeparator) {
            target.Append(
                winrt::Microsoft::UI::Xaml::Controls::MenuFlyoutSeparator());
            pendingSeparator = false;
        }

        target.Append(CreateExplorerCommandLeafItem(session, cmd, fullTitle,
                                                    state, icon));
        addedHere++;
        totalAppended++;
    }

    return addedHere;
}

// Instantiate a standalone shell CLSID (IContextMenu or IExplorerCommand) and
// populate a flyout
static std::shared_ptr<HostedShellMenuSession> PopulateHostedShellMenu(
    CLSID const& clsid,
    HWND hExplorerWnd,
    IShellView* pShellView,
    winrt::Windows::Foundation::Collections::IVector<
        winrt::Microsoft::UI::Xaml::Controls::MenuFlyoutItemBase> const& target,
    winrt::Microsoft::UI::Xaml::ElementTheme theme,
    size_t* outAppendedCount) {
    if (outAppendedCount) {
        *outAppendedCount = 0;
    }
    if (!pShellView || g_unloading) {
        return nullptr;
    }

    ShellSelectionSnapshot snap =
        CaptureShellSelectionSnapshot(hExplorerWnd, pShellView);
    if (!snap.hasSelection && !snap.folderPidl) {
        return nullptr;
    }

    winrt::com_ptr<IUnknown> handler;
    HRESULT hr = CoCreateInstance(clsid, nullptr,
                                  CLSCTX_INPROC_SERVER | CLSCTX_LOCAL_SERVER,
                                  IID_PPV_ARGS(handler.put()));
    if (FAILED(hr) || !handler) {
        Wh_Log(L"CoCreateInstance failed for shell CLSID: %08X",
               static_cast<unsigned int>(hr));
        return nullptr;
    }

    auto session = std::make_shared<HostedShellMenuSession>();
    session->hExplorerWnd = hExplorerWnd;
    session->folderPath = std::move(snap.folderPath);
    session->folderPidl = std::move(snap.folderPidl);
    session->dataObject = std::move(snap.dataObject);
    session->shellItems = std::move(snap.shellItems);

    if (auto objWithSite = handler.try_as<IObjectWithSite>()) {
        if (SUCCEEDED(objWithSite->SetSite(pShellView))) {
            session->sitedObjects.push_back(objWithSite);
        }
    }

    // Path A: Classic IShellExtInit + IContextMenu handler (WinRAR, 7-Zip,
    // TeraCopy, etc.)
    auto extInit = handler.try_as<IShellExtInit>();
    auto contextMenu = handler.try_as<IContextMenu>();
    bool canInitContextMenu =
        !snap.hasSelection || (session->dataObject != nullptr);
    if (extInit && contextMenu && canInitContextMenu) {
        HRESULT initHr = extInit->Initialize(
            session->folderPidl.ptr,
            snap.hasSelection ? session->dataObject.get() : nullptr, nullptr);
        if (SUCCEEDED(initHr)) {
            session->contextMenu = contextMenu;
            session->contextMenu2 = contextMenu.try_as<IContextMenu2>();
            session->contextMenu3 = contextMenu.try_as<IContextMenu3>();
            session->hMenu = CreatePopupMenu();

            if (session->hMenu) {
                HRESULT qcmHr = session->contextMenu->QueryContextMenu(
                    session->hMenu, 0, kShellMenuCmdFirst, kShellMenuCmdLast,
                    CMF_NORMAL | CMF_EXPLORE);
                if (SUCCEEDED(qcmHr) && GetMenuItemCount(session->hMenu) > 0) {
                    HMENU menuToWalk = session->hMenu;
                    if (HMENU unwrapped = FindSingleUnwrappableSubMenu(
                            *session, session->hMenu)) {
                        menuToWalk = unwrapped;
                    }

                    size_t totalAppended = 0;
                    AppendNativeHMenuToFlyout(menuToWalk, session, target, 0,
                                              totalAppended);
                    if (outAppendedCount) {
                        *outAppendedCount = totalAppended;
                    }
                    if (totalAppended > 0) {
                        return session;
                    }
                }
            }
        }
        // Release Path A handles cleanly before attempting Path B on
        // dual-interface handlers
        session->ResetContextMenuState();
    }

    // Path B: Modern Windows 11 IExplorerCommand handler (NanaZip, Terminal,
    // PowerToys, etc.)
    if (auto expCmd = handler.try_as<IExplorerCommand>()) {
        EXPCMDSTATE rootState =
            QueryExplorerCommandState(expCmd.get(), session->shellItems.get());
        if (!(rootState & ECS_HIDDEN)) {
            EXPCMDFLAGS rootFlags = ECF_DEFAULT;
            expCmd->GetFlags(&rootFlags);

            winrt::com_ptr<IEnumExplorerCommand> subEnum;
            if ((rootFlags & ECF_HASSUBCOMMANDS) &&
                SUCCEEDED(expCmd->EnumSubCommands(subEnum.put())) && subEnum) {
                session->explorerCommands.push_back(expCmd);
                size_t totalAppended = 0;
                AppendExplorerCommandsToFlyout(subEnum.get(), session, target,
                                               theme, 0, totalAppended);
                if (outAppendedCount) {
                    *outAppendedCount = totalAppended;
                }
                if (totalAppended > 0) {
                    return session;
                }
            } else {
                PWSTR rawTitle = nullptr;
                std::wstring fullTitle;
                if (SUCCEEDED(expCmd->GetTitle(session->shellItems.get(),
                                               &rawTitle)) &&
                    rawTitle) {
                    fullTitle = StripMenuMnemonics(rawTitle);
                    CoTaskMemFree(rawTitle);
                }
                if (!fullTitle.empty()) {
                    winrt::Microsoft::UI::Xaml::Controls::IconElement icon{
                        nullptr};
                    PWSTR rawIcon = nullptr;
                    if (SUCCEEDED(expCmd->GetIcon(session->shellItems.get(),
                                                  &rawIcon)) &&
                        rawIcon) {
                        icon = TryCreateIconElement(rawIcon, L"", theme);
                        CoTaskMemFree(rawIcon);
                    }

                    target.Append(CreateExplorerCommandLeafItem(
                        session, expCmd, fullTitle, rootState, icon));
                    if (outAppendedCount) {
                        *outAppendedCount = 1;
                    }
                    return session;
                }
            }
        }
    }

    session->Cleanup();
    return nullptr;
}

// ============================================================================
// Forward Declarations for CommandBar Coordination
// ============================================================================

static bool IsOurElement(
    winrt::Microsoft::UI::Xaml::Controls::ICommandBarElement const& command);
static void QueueCommandBarUpdate(
    winrt::weak_ref<winrt::Microsoft::UI::Xaml::Controls::CommandBar> const&
        weakCommandBar,
    bool fullUpdate);

// ============================================================================
// System Default Buttons Visibility & Custom Label Overrides
// ============================================================================

// Tracked state for built-in Explorer UIElements so visibility and labels
// restore cleanly
struct ManagedElement {
    winrt::weak_ref<winrt::Microsoft::UI::Xaml::UIElement> element;
    int identifiedIndex = -1;
    bool hasIdentifiedIndex = false;
    bool hasOriginalVisibility = false;
    winrt::Microsoft::UI::Xaml::Visibility originalVisibility =
        winrt::Microsoft::UI::Xaml::Visibility::Visible;
    bool hasOriginalOverflow = false;
    winrt::Microsoft::UI::Xaml::Controls::CommandBarOverflowButtonVisibility
        originalOverflow = winrt::Microsoft::UI::Xaml::Controls::
            CommandBarOverflowButtonVisibility::Auto;
    bool watchedVisibility = false;
    int64_t visibilityToken = 0;

    bool hasOriginalLabel = false;
    winrt::hstring originalLabel;
    winrt::hstring originalAutomationName;
    bool hasOriginalLabelPosition = false;
    winrt::Microsoft::UI::Xaml::Controls::CommandBarLabelPosition
        originalLabelPosition = winrt::Microsoft::UI::Xaml::Controls::
            CommandBarLabelPosition::Default;
    bool hasOriginalIsCompact = false;
    bool originalIsCompact = false;
    bool watchedLabel = false;
    int64_t labelToken = 0;
    int64_t labelPositionToken = 0;
    int64_t isCompactToken = 0;
};

// Categories of built-in command bar elements managed by hideDefaultButtons
enum class ManagedKind {
    Button,
    SeparatorAfter,
    GroupSeparator,
    OverflowElement,
};

// Entry in a separator group tracking neighboring built-in buttons
struct GroupMember {
    winrt::weak_ref<winrt::Microsoft::UI::Xaml::UIElement> element;
    int defaultButtonIndex;
};

// Descriptor specifying why a built-in command bar element's visibility is
// managed
struct ManagedTarget {
    ManagedKind kind;
    int index = 0;
    std::shared_ptr<std::vector<GroupMember>> group;
};

static thread_local std::vector<ManagedElement> g_managedElements;
static thread_local int g_settingVisibilityDepth = 0;
static thread_local int g_settingLabelDepth = 0;

// Find an existing ManagedElement entry for a XAML UIElement on the current UI
// thread
static ManagedElement* FindManagedElement(
    winrt::Microsoft::UI::Xaml::UIElement const& element) {
    for (auto& entry : g_managedElements) {
        if (entry.element.get() == element) {
            return &entry;
        }
    }
    return nullptr;
}

// Retrieve or allocate a ManagedElement entry while pruning expired weak
// references
static ManagedElement& GetManagedElement(
    winrt::Microsoft::UI::Xaml::UIElement const& element) {
    std::erase_if(g_managedElements, [](ManagedElement const& entry) {
        return !entry.element.get();
    });

    if (auto* entry = FindManagedElement(element)) {
        return *entry;
    }

    g_managedElements.push_back({winrt::make_weak(element)});
    return g_managedElements.back();
}

// Extract the SVG or Bitmap URI string from a built-in AppBarButton's Icon
// property
static std::wstring GetButtonIconUri(
    winrt::Microsoft::UI::Xaml::Controls::AppBarButton const& button) try {
    auto icon = button.Icon();
    if (!icon) {
        return std::wstring();
    }

    winrt::Windows::Foundation::Uri uri{nullptr};
    if (auto imageIcon =
            icon.try_as<winrt::Microsoft::UI::Xaml::Controls::ImageIcon>()) {
        if (auto source = imageIcon.Source()) {
            if (auto svgSource =
                    source.try_as<winrt::Microsoft::UI::Xaml::Media::Imaging::
                                      SvgImageSource>()) {
                uri = svgSource.UriSource();
            }
        }
    } else if (auto iconSourceElement =
                   icon.try_as<winrt::Microsoft::UI::Xaml::Controls::
                                   IconSourceElement>()) {
        if (auto iconSource = iconSourceElement.IconSource()) {
            if (auto imageIconSource =
                    iconSource.try_as<winrt::Microsoft::UI::Xaml::Controls::
                                          ImageIconSource>()) {
                if (auto source = imageIconSource.ImageSource()) {
                    if (auto svgSource =
                            source.try_as<winrt::Microsoft::UI::Xaml::Media::
                                              Imaging::SvgImageSource>()) {
                        uri = svgSource.UriSource();
                    }
                }
            }
        }
    } else if (auto bitmapIcon =
                   icon.try_as<
                       winrt::Microsoft::UI::Xaml::Controls::BitmapIcon>()) {
        uri = bitmapIcon.UriSource();
    }

    if (!uri) {
        return std::wstring();
    }
    return std::wstring{uri.AbsoluteUri()};
} catch (...) {
    return std::wstring();
}

// Read the UI Automation AutomationId string attached to a FrameworkElement
static std::wstring GetAutomationId(
    winrt::Microsoft::UI::Xaml::FrameworkElement const& element) {
    try {
        return std::wstring{winrt::Microsoft::UI::Xaml::Automation::
                                AutomationProperties::GetAutomationId(element)};
    } catch (...) {
        return std::wstring();
    }
}

// Identify which kDefaultButtons index a built-in Explorer AppBarButton matches
static int IdentifyDefaultButton(
    winrt::Microsoft::UI::Xaml::Controls::AppBarButton const& button) {
    if (auto* managed = FindManagedElement(button);
        managed && managed->hasIdentifiedIndex) {
        return managed->identifiedIndex;
    }

    auto cacheAndReturn = [&](int idx) -> int {
        if (idx >= 0) {
            auto& entry = GetManagedElement(button);
            entry.identifiedIndex = idx;
            entry.hasIdentifiedIndex = true;
        }
        return idx;
    };

    std::wstring uri = ToLower(GetButtonIconUri(button));
    std::wstring autoId = GetAutomationId(button);

    std::wstring nameStr;
    try {
        nameStr = std::wstring(button.Name());
    } catch (...) {
    }

    std::wstring labelStr;
    try {
        labelStr = std::wstring(button.Label());
    } catch (...) {
    }

    std::wstring accessName;
    try {
        accessName = std::wstring(winrt::Microsoft::UI::Xaml::Automation::
                                      AutomationProperties::GetName(button));
    } catch (...) {
    }

    if (!uri.empty()) {
        size_t slash = uri.find_last_of(L'/');
        std::wstring_view fileName =
            slash == std::wstring::npos
                ? std::wstring_view(uri)
                : std::wstring_view(uri).substr(slash + 1);
        if (fileName.starts_with(L"windows.iconsize.")) {
            return cacheAndReturn(kViewButtonIndex);
        }
        if (fileName.find(L"emptyrecyclebin") != std::wstring_view::npos) {
            return cacheAndReturn(16);
        }
        if (fileName.find(L"restoreall") != std::wstring_view::npos) {
            return cacheAndReturn(15);
        }
        if (fileName.find(L"undelete") != std::wstring_view::npos ||
            fileName.find(L"restore") != std::wstring_view::npos) {
            return cacheAndReturn(14);
        }

        for (int i = 0; i < kDefaultButtonCount; i++) {
            if (kDefaultButtons[i].svgFileName &&
                fileName == kDefaultButtons[i].svgFileName) {
                return cacheAndReturn(i);
            }
        }
    }

    for (int i = 0; i < kDefaultButtonCount; i++) {
        if (kDefaultButtons[i].automationId) {
            std::wstring target = kDefaultButtons[i].automationId;
            if ((!autoId.empty() &&
                 autoId.find(target) != std::wstring::npos) ||
                (!nameStr.empty() &&
                 nameStr.find(target) != std::wstring::npos)) {
                return cacheAndReturn(i);
            }
        }
    }

    auto hasPhrase = [](const std::wstring& str, const std::wstring& word1,
                        const std::wstring& word2) {
        std::wstring lower = ToLower(str);
        return lower.find(word1) != std::wstring::npos &&
               lower.find(word2) != std::wstring::npos;
    };

    if (hasPhrase(labelStr, L"empty", L"recycle") ||
        hasPhrase(accessName, L"empty", L"recycle") ||
        hasPhrase(labelStr, L"empty", L"bin") ||
        hasPhrase(accessName, L"empty", L"bin")) {
        return cacheAndReturn(16);
    }

    if (hasPhrase(labelStr, L"restore", L"selected") ||
        hasPhrase(accessName, L"restore", L"selected")) {
        return cacheAndReturn(14);
    }

    if (hasPhrase(labelStr, L"restore", L"all") ||
        hasPhrase(accessName, L"restore", L"all")) {
        return cacheAndReturn(15);
    }

    return -1;
}

// Apply user-configured text label overrides to built-in Explorer buttons
// safely
static void ApplyCustomLabel(
    winrt::Microsoft::UI::Xaml::Controls::AppBarButton const& button,
    int defaultButtonIndex) {
    if (defaultButtonIndex < 0 || defaultButtonIndex >= kDefaultButtonCount) {
        return;
    }

    std::wstring overrideLabel;
    {
        std::lock_guard<std::mutex> lock(g_settings.mutex);
        overrideLabel = g_settings.customLabels[defaultButtonIndex];
    }

    if (overrideLabel.empty()) {
        return;
    }

    auto& entry = GetManagedElement(button);
    entry.identifiedIndex = defaultButtonIndex;
    entry.hasIdentifiedIndex = true;

    if (!entry.hasOriginalLabel) {
        winrt::hstring currentLabel = button.Label();
        if (currentLabel != overrideLabel) {
            entry.originalLabel = currentLabel;
            try {
                entry.originalAutomationName = winrt::Microsoft::UI::Xaml::
                    Automation::AutomationProperties::GetName(button);
            } catch (...) {
            }
            entry.hasOriginalLabel = true;
        }
    }
    if (!entry.hasOriginalLabelPosition) {
        entry.originalLabelPosition = button.LabelPosition();
        entry.hasOriginalLabelPosition = true;
    }
    if (!entry.hasOriginalIsCompact) {
        entry.originalIsCompact = button.IsCompact();
        entry.hasOriginalIsCompact = true;
    }

    if (!entry.watchedLabel) {
        entry.labelToken = button.RegisterPropertyChangedCallback(
            winrt::Microsoft::UI::Xaml::Controls::AppBarButton::LabelProperty(),
            [defaultButtonIndex](
                winrt::Microsoft::UI::Xaml::DependencyObject const& sender,
                winrt::Microsoft::UI::Xaml::DependencyProperty const&) {
                UiCallScope scope;
                if (g_unloading || g_settingLabelDepth > 0) {
                    return;
                }
                if (auto btn = sender.try_as<winrt::Microsoft::UI::Xaml::
                                                 Controls::AppBarButton>()) {
                    ApplyCustomLabel(btn, defaultButtonIndex);
                }
            });

        entry.labelPositionToken = button.RegisterPropertyChangedCallback(
            winrt::Microsoft::UI::Xaml::Controls::AppBarButton::
                LabelPositionProperty(),
            [](winrt::Microsoft::UI::Xaml::DependencyObject const& sender,
               winrt::Microsoft::UI::Xaml::DependencyProperty const&) {
                UiCallScope scope;
                if (g_unloading || g_settingLabelDepth > 0) {
                    return;
                }
                if (auto btn = sender.try_as<winrt::Microsoft::UI::Xaml::
                                                 Controls::AppBarButton>()) {
                    if (btn.LabelPosition() !=
                        winrt::Microsoft::UI::Xaml::Controls::
                            CommandBarLabelPosition::Default) {
                        g_settingLabelDepth++;
                        try {
                            btn.LabelPosition(
                                winrt::Microsoft::UI::Xaml::Controls::
                                    CommandBarLabelPosition::Default);
                        } catch (...) {
                        }
                        g_settingLabelDepth--;
                    }
                }
            });

        entry.isCompactToken = button.RegisterPropertyChangedCallback(
            winrt::Microsoft::UI::Xaml::Controls::AppBarButton::
                IsCompactProperty(),
            [](winrt::Microsoft::UI::Xaml::DependencyObject const& sender,
               winrt::Microsoft::UI::Xaml::DependencyProperty const&) {
                UiCallScope scope;
                if (g_unloading || g_settingLabelDepth > 0) {
                    return;
                }
                if (auto btn = sender.try_as<winrt::Microsoft::UI::Xaml::
                                                 Controls::AppBarButton>()) {
                    if (btn.IsCompact()) {
                        g_settingLabelDepth++;
                        try {
                            btn.IsCompact(false);
                        } catch (...) {
                        }
                        g_settingLabelDepth--;
                    }
                }
            });

        entry.watchedLabel = true;
    }

    if (button.Label() != overrideLabel) {
        g_settingLabelDepth++;
        try {
            button.Label(overrideLabel);
            winrt::Microsoft::UI::Xaml::Automation::AutomationProperties::
                SetName(button, overrideLabel);
        } catch (...) {
            Wh_Log(L"Error %08X", winrt::to_hresult().value);
        }
        g_settingLabelDepth--;
    }

    if (button.LabelPosition() != winrt::Microsoft::UI::Xaml::Controls::
                                      CommandBarLabelPosition::Default) {
        g_settingLabelDepth++;
        try {
            button.LabelPosition(winrt::Microsoft::UI::Xaml::Controls::
                                     CommandBarLabelPosition::Default);
        } catch (...) {
        }
        g_settingLabelDepth--;
    }

    if (button.IsCompact()) {
        g_settingLabelDepth++;
        try {
            button.IsCompact(false);
        } catch (...) {
        }
        g_settingLabelDepth--;
    }
}

// Query Explorer's underlying intended visibility for a managed element
static winrt::Microsoft::UI::Xaml::Visibility EffectiveVisibility(
    winrt::Microsoft::UI::Xaml::UIElement const& element) {
    auto* entry = FindManagedElement(element);
    if (entry && entry->hasOriginalVisibility) {
        return entry->originalVisibility;
    }
    return element.Visibility();
}

static bool ShouldHide(ManagedTarget const& target);

// Determine whether all built-in buttons following a group separator are hidden
static bool IsGroupHidden(
    std::shared_ptr<std::vector<GroupMember>> const& group) {
    if (!group || group->empty()) {
        return false;
    }
    for (auto const& member : *group) {
        auto element = member.element.get();
        if (!element) {
            continue;
        }
        if (member.defaultButtonIndex >= 0 &&
            ShouldHide({ManagedKind::Button, member.defaultButtonIndex})) {
            continue;
        }
        if (EffectiveVisibility(element) ==
            winrt::Microsoft::UI::Xaml::Visibility::Collapsed) {
            continue;
        }
        return false;
    }
    return true;
}

// Evaluate whether a built-in button, separator, or overflow element should
// collapse
static bool ShouldHide(ManagedTarget const& target) {
    if (target.kind == ManagedKind::GroupSeparator) {
        return IsGroupHidden(target.group);
    }

    std::lock_guard<std::mutex> lock(g_settings.mutex);
    switch (target.kind) {
        case ManagedKind::Button:
            return g_settings.hideDefaultButtons[target.index];
        case ManagedKind::SeparatorAfter:
            return g_settings.hideSeparatorAfterButton[target.index];
        case ManagedKind::OverflowElement:
            return g_settings.hideMoreButton;
        case ManagedKind::GroupSeparator:
            break;
    }
    return false;
}

// Mutate a UIElement's Visibility while suppressing self-triggered callbacks
static void SetVisibilityInternal(
    winrt::Microsoft::UI::Xaml::UIElement const& element,
    winrt::Microsoft::UI::Xaml::Visibility visibility) {
    g_settingVisibilityDepth++;
    try {
        element.Visibility(visibility);
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
    }
    g_settingVisibilityDepth--;
}

// Subscribe to VisibilityProperty changes so Explorer cannot un-hide suppressed
// buttons
static void WatchVisibility(
    winrt::Microsoft::UI::Xaml::UIElement const& element,
    ManagedTarget const& target,
    winrt::weak_ref<winrt::Microsoft::UI::Xaml::Controls::CommandBar> const&
        owner) {
    int64_t token = element.RegisterPropertyChangedCallback(
        winrt::Microsoft::UI::Xaml::UIElement::VisibilityProperty(),
        [target, owner](
            winrt::Microsoft::UI::Xaml::DependencyObject const& sender,
            winrt::Microsoft::UI::Xaml::DependencyProperty const&) {
            UiCallScope scope;
            if (g_unloading || g_settingVisibilityDepth > 0) {
                return;
            }
            auto uiElement =
                sender.try_as<winrt::Microsoft::UI::Xaml::UIElement>();
            if (!uiElement) {
                return;
            }

            winrt::Microsoft::UI::Xaml::Visibility visibility =
                uiElement.Visibility();
            {
                auto& entry = GetManagedElement(uiElement);
                entry.originalVisibility = visibility;
                entry.hasOriginalVisibility = true;
            }

            if (target.kind != ManagedKind::GroupSeparator &&
                visibility !=
                    winrt::Microsoft::UI::Xaml::Visibility::Collapsed &&
                ShouldHide(target)) {
                SetVisibilityInternal(
                    uiElement,
                    winrt::Microsoft::UI::Xaml::Visibility::Collapsed);
            }
            QueueCommandBarUpdate(owner, false);
        });

    auto& entry = GetManagedElement(element);
    entry.watchedVisibility = true;
    entry.visibilityToken = token;
}

// Apply or restore managed visibility on a built-in UIElement
static void SetManagedVisibility(
    winrt::Microsoft::UI::Xaml::UIElement const& element,
    ManagedTarget const& target,
    bool forceShow,
    winrt::weak_ref<winrt::Microsoft::UI::Xaml::Controls::CommandBar> const&
        owner) {
    winrt::Microsoft::UI::Xaml::Visibility original;
    bool watch;
    {
        auto& entry = GetManagedElement(element);
        if (!entry.hasOriginalVisibility) {
            entry.originalVisibility = element.Visibility();
            entry.hasOriginalVisibility = true;
        }
        original = entry.originalVisibility;
        watch = !forceShow && !entry.watchedVisibility;
    }

    if (watch) {
        WatchVisibility(element, target, owner);
    }
    SetVisibilityInternal(
        element, !forceShow && ShouldHide(target)
                     ? winrt::Microsoft::UI::Xaml::Visibility::Collapsed
                     : original);
}

// Recursively locate a named child FrameworkElement inside a CommandBar
// template (depth-capped)
static winrt::Microsoft::UI::Xaml::FrameworkElement FindDescendantByName(
    winrt::Microsoft::UI::Xaml::DependencyObject const& root,
    std::wstring_view name,
    int depth = 0) try {
    if (!root || depth > 64) {
        return nullptr;
    }
    int count =
        winrt::Microsoft::UI::Xaml::Media::VisualTreeHelper::GetChildrenCount(
            root);
    for (int i = 0; i < count; i++) {
        auto child =
            winrt::Microsoft::UI::Xaml::Media::VisualTreeHelper::GetChild(root,
                                                                          i);
        if (auto element =
                child.try_as<winrt::Microsoft::UI::Xaml::FrameworkElement>();
            element && element.Name() == name) {
            return element;
        }
        if (auto found = FindDescendantByName(child, name, depth + 1)) {
            return found;
        }
    }
    return nullptr;
} catch (...) {
    return nullptr;
}

// Scan PrimaryCommands to enforce built-in button hiding, separators, and
// custom labels
static void ApplyDefaultButtonVisibility(
    winrt::Microsoft::UI::Xaml::Controls::CommandBar const& commandBar,
    bool forceShow = false) {
    bool hideMore;
    {
        std::lock_guard<std::mutex> lock(g_settings.mutex);
        hideMore = g_settings.hideMoreButton;
    }

    bool isPrimary = commandBar.Name() == L"FileExplorerCommandBar";
    auto weakCommandBar = winrt::make_weak(commandBar);
    auto setVisibility =
        [&weakCommandBar, forceShow](
            winrt::Microsoft::UI::Xaml::UIElement const& element,
            ManagedTarget const& target) {
            SetManagedVisibility(element, target, forceShow, weakCommandBar);
        };

    auto commands = commandBar.PrimaryCommands();
    uint32_t count = commands.Size();

    struct ScannedEntry {
        winrt::Microsoft::UI::Xaml::Controls::ICommandBarElement command{
            nullptr};
        bool isOurs = false;
        bool isSeparator = false;
        bool isDetailsToggle = false;
        int defaultIndex = -1;
    };

    std::vector<ScannedEntry> entries;
    entries.reserve(count);

    for (uint32_t i = 0; i < count; i++) {
        ScannedEntry entry;
        entry.command = commands.GetAt(i);
        entry.isOurs = IsOurElement(entry.command);
        entry.isSeparator =
            !entry.isOurs &&
            static_cast<bool>(
                entry.command.try_as<
                    winrt::Microsoft::UI::Xaml::Controls::AppBarSeparator>());

        if (!entry.isOurs && !entry.isSeparator) {
            if (auto button =
                    entry.command.try_as<
                        winrt::Microsoft::UI::Xaml::Controls::AppBarButton>()) {
                int defIdx = IdentifyDefaultButton(button);
                if (defIdx == kDetailsButtonIndex ||
                    GetAutomationId(button) == L"DetailsPaneToggleButton") {
                    entry.isDetailsToggle = true;
                    entry.defaultIndex = kDetailsButtonIndex;
                } else {
                    entry.defaultIndex = defIdx;
                }
            }
        }
        entries.push_back(std::move(entry));
    }

    uint32_t firstCustomIndex = count;
    for (uint32_t i = 0; i < count; i++) {
        if (entries[i].isOurs) {
            firstCustomIndex = i;
            break;
        }
    }

    uint32_t viewSeparatorIndex = count;
    if (firstCustomIndex > 0 && firstCustomIndex < count &&
        entries[firstCustomIndex - 1].isSeparator) {
        viewSeparatorIndex = firstCustomIndex - 1;
    } else {
        for (uint32_t i = count; i > 0; i--) {
            if (entries[i - 1].isSeparator) {
                viewSeparatorIndex = i - 1;
                break;
            }
        }
    }

    auto collectGroup = [&entries, count](uint32_t separatorIndex) {
        auto group = std::make_shared<std::vector<GroupMember>>();
        for (uint32_t i = separatorIndex + 1; i < count; i++) {
            auto const& entry = entries[i];
            if (entry.isSeparator || entry.isOurs) {
                break;
            }
            if (auto element =
                    entry.command
                        .try_as<winrt::Microsoft::UI::Xaml::UIElement>()) {
                group->push_back(
                    {winrt::make_weak(element), entry.defaultIndex});
            }
        }
        return group;
    };

    int prevIndex = -1;
    for (uint32_t i = 0; i < count; i++) {
        auto const& entry = entries[i];
        if (entry.isOurs) {
            prevIndex = -1;
            continue;
        }

        if (entry.isSeparator) {
            auto separator = entry.command.as<
                winrt::Microsoft::UI::Xaml::Controls::AppBarSeparator>();
            int target = -1;
            if (prevIndex == kNewButtonIndex) {
                target = kNewButtonIndex;
            } else if (prevIndex == kDeleteButtonIndex) {
                target = kDeleteButtonIndex;
            } else if (i == viewSeparatorIndex) {
                target = kViewButtonIndex;
            }

            if (target >= 0) {
                setVisibility(separator, {ManagedKind::SeparatorAfter, target});
            } else {
                setVisibility(separator, {ManagedKind::GroupSeparator, -1,
                                          collectGroup(i)});
            }
            prevIndex = -1;
            continue;
        }

        if (entry.isDetailsToggle) {
            auto button =
                entry.command
                    .as<winrt::Microsoft::UI::Xaml::Controls::AppBarButton>();
            if (forceShow) {
                if (auto* managed = FindManagedElement(button);
                    managed && managed->hasOriginalVisibility) {
                    SetVisibilityInternal(button, managed->originalVisibility);
                }
            } else if (ShouldHide({ManagedKind::Button, kDetailsButtonIndex})) {
                setVisibility(button,
                              {ManagedKind::Button, kDetailsButtonIndex});
            }
            if (!forceShow) {
                ApplyCustomLabel(button, kDetailsButtonIndex);
            }
            prevIndex = -1;
            continue;
        }

        if (entry.defaultIndex >= 0) {
            auto button =
                entry.command
                    .as<winrt::Microsoft::UI::Xaml::Controls::AppBarButton>();
            if (forceShow) {
                if (auto* managed = FindManagedElement(button);
                    managed && managed->hasOriginalVisibility) {
                    SetVisibilityInternal(button, managed->originalVisibility);
                }
            } else if (ShouldHide({ManagedKind::Button, entry.defaultIndex})) {
                setVisibility(button,
                              {ManagedKind::Button, entry.defaultIndex});
            }
            if (!forceShow) {
                ApplyCustomLabel(button, entry.defaultIndex);
            }
        }

        prevIndex = entry.defaultIndex;
    }

    if (isPrimary) {
        winrt::Microsoft::UI::Xaml::Controls::CommandBarOverflowButtonVisibility
            originalOverflow;
        {
            auto& entry = GetManagedElement(commandBar);
            if (!entry.hasOriginalOverflow) {
                entry.originalOverflow = commandBar.OverflowButtonVisibility();
                entry.hasOriginalOverflow = true;
            }
            originalOverflow = entry.originalOverflow;
        }

        commandBar.OverflowButtonVisibility(
            !forceShow && hideMore
                ? winrt::Microsoft::UI::Xaml::Controls::
                      CommandBarOverflowButtonVisibility::Collapsed
                : originalOverflow);
        if (auto overflowSeparator =
                FindDescendantByName(commandBar, L"OverflowSeparator")) {
            setVisibility(overflowSeparator, {ManagedKind::OverflowElement});
        }
    }
}

// Unregister all DependencyProperty callbacks and restore modified system
// labels on thread
static void UnwatchManagedElementsForCurrentThread() {
    for (auto& entry : g_managedElements) {
        auto element = entry.element.get();

        if (entry.watchedVisibility) {
            int64_t token = entry.visibilityToken;
            entry.watchedVisibility = false;
            entry.visibilityToken = 0;
            if (element) {
                try {
                    element.UnregisterPropertyChangedCallback(
                        winrt::Microsoft::UI::Xaml::UIElement::
                            VisibilityProperty(),
                        token);
                } catch (...) {
                    Wh_Log(L"Error %08X", winrt::to_hresult().value);
                }
            }
        }

        if (entry.watchedLabel) {
            int64_t lblToken = entry.labelToken;
            int64_t posToken = entry.labelPositionToken;
            int64_t cmpToken = entry.isCompactToken;
            entry.watchedLabel = false;
            entry.labelToken = 0;
            entry.labelPositionToken = 0;
            entry.isCompactToken = 0;
            if (element) {
                if (auto button =
                        element.try_as<winrt::Microsoft::UI::Xaml::Controls::
                                           AppBarButton>()) {
                    try {
                        button.UnregisterPropertyChangedCallback(
                            winrt::Microsoft::UI::Xaml::Controls::AppBarButton::
                                LabelProperty(),
                            lblToken);
                    } catch (...) {
                    }
                    try {
                        button.UnregisterPropertyChangedCallback(
                            winrt::Microsoft::UI::Xaml::Controls::AppBarButton::
                                LabelPositionProperty(),
                            posToken);
                    } catch (...) {
                    }
                    try {
                        button.UnregisterPropertyChangedCallback(
                            winrt::Microsoft::UI::Xaml::Controls::AppBarButton::
                                IsCompactProperty(),
                            cmpToken);
                    } catch (...) {
                    }
                }
            }
        }

        if (element) {
            if (auto button =
                    element.try_as<
                        winrt::Microsoft::UI::Xaml::Controls::AppBarButton>()) {
                g_settingLabelDepth++;
                if (entry.hasOriginalLabel) {
                    try {
                        button.Label(entry.originalLabel);
                        winrt::Microsoft::UI::Xaml::Automation::
                            AutomationProperties::SetName(
                                button, entry.originalAutomationName);
                    } catch (...) {
                    }
                    entry.hasOriginalLabel = false;
                }
                if (entry.hasOriginalLabelPosition) {
                    try {
                        button.LabelPosition(entry.originalLabelPosition);
                    } catch (...) {
                    }
                    entry.hasOriginalLabelPosition = false;
                }
                if (entry.hasOriginalIsCompact) {
                    try {
                        button.IsCompact(entry.originalIsCompact);
                    } catch (...) {
                    }
                    entry.hasOriginalIsCompact = false;
                }
                g_settingLabelDepth--;
            }
        }
    }
}

// Clear all tracked built-in element entries on the current thread
static void ForgetManagedElementsForCurrentThread() {
    g_managedElements.clear();
}

// ============================================================================
// Custom Toolbar Buttons, Settings Gear Button, Dynamic Menus & Shell Flyouts
// ============================================================================

// Check whether a CommandBar element was created by this mod
static bool IsOurElement(
    winrt::Microsoft::UI::Xaml::Controls::ICommandBarElement const& command) {
    auto element =
        command.try_as<winrt::Microsoft::UI::Xaml::FrameworkElement>();
    if (!element) {
        return false;
    }
    std::wstring_view name{element.Name()};
    return name.starts_with(kButtonNamePrefix);
}

// Check whether a CommandBar already contains our custom toolbar elements
static bool HasOurElements(
    winrt::Microsoft::UI::Xaml::Controls::CommandBar const& commandBar) {
    for (auto const& command : commandBar.PrimaryCommands()) {
        if (IsOurElement(command)) {
            return true;
        }
    }
    return false;
}

// Determine whether an ActionItem should render as a dropdown menu button
static bool IsDropdownMenuItem(ActionItem const& item) {
    return (item.isMenu && !item.subItems.empty()) ||
           IsShellClsidCommand(item.command);
}

// Timer entry managing delayed hover-open flyout activation on dropdown buttons
struct HoverTimerEntry {
    winrt::weak_ref<winrt::Microsoft::UI::Xaml::Controls::AppBarButton> button;
    winrt::Microsoft::UI::Xaml::DispatcherTimer timer{nullptr};
    winrt::event_token tickToken{};
};

static thread_local std::vector<HoverTimerEntry> g_hoverTimers;

// Stop and detach a hover timer's Tick event handler safely
static void ReleaseHoverTimer(HoverTimerEntry const& entry) {
    if (!entry.timer) {
        return;
    }
    try {
        entry.timer.Stop();
        entry.timer.Tick(entry.tickToken);
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
    }
}

// Record a hover DispatcherTimer while pruning timers for destroyed buttons
static void TrackHoverTimer(
    winrt::Microsoft::UI::Xaml::Controls::AppBarButton const& button,
    winrt::Microsoft::UI::Xaml::DispatcherTimer const& timer,
    winrt::event_token tickToken) {
    for (auto it = g_hoverTimers.begin(); it != g_hoverTimers.end();) {
        if (!it->button.get()) {
            ReleaseHoverTimer(*it);
            it = g_hoverTimers.erase(it);
        } else {
            ++it;
        }
    }
    g_hoverTimers.push_back({winrt::make_weak(button), timer, tickToken});
}

// Stop and release all dropdown hover timers on the current UI thread
static void StopHoverTimersForCurrentThread() {
    std::vector<HoverTimerEntry> taken;
    taken.swap(g_hoverTimers);
    for (auto const& entry : taken) {
        ReleaseHoverTimer(entry);
    }
}

// Attach unload-safe pointer hover handlers to automatically open a menu flyout
static void SetUpOpenOnHover(
    winrt::Microsoft::UI::Xaml::Controls::AppBarButton const& button,
    int hoverDelayMs,
    std::function<void()> const& open) {
    if (hoverDelayMs <= 0) {
        TrackRevoker(button,
                     button.PointerEntered(
                         winrt::auto_revoke,
                         [open](winrt::Windows::Foundation::IInspectable const&,
                                winrt::Microsoft::UI::Xaml::Input::
                                    PointerRoutedEventArgs const&) {
                             UiCallScope scope;
                             if (!g_unloading) {
                                 open();
                             }
                         }));
        return;
    }

    winrt::Microsoft::UI::Xaml::DispatcherTimer timer;
    timer.Interval(std::chrono::milliseconds(hoverDelayMs));

    auto tickToken = timer.Tick(
        [open](winrt::Windows::Foundation::IInspectable const& sender,
               winrt::Windows::Foundation::IInspectable const&) {
            UiCallScope scope;
            if (auto t = sender.try_as<
                         winrt::Microsoft::UI::Xaml::DispatcherTimer>()) {
                t.Stop();
            }
            if (!g_unloading) {
                open();
            }
        });

    TrackHoverTimer(button, timer, tickToken);

    TrackRevoker(button,
                 button.PointerEntered(
                     winrt::auto_revoke,
                     [timer](winrt::Windows::Foundation::IInspectable const&,
                             winrt::Microsoft::UI::Xaml::Input::
                                 PointerRoutedEventArgs const&) {
                         UiCallScope scope;
                         if (!g_unloading) {
                             timer.Stop();
                             timer.Start();
                         }
                     }));

    auto stopTimer =
        [timer](
            winrt::Windows::Foundation::IInspectable const&,
            winrt::Microsoft::UI::Xaml::Input::PointerRoutedEventArgs const&) {
            UiCallScope scope;
            if (!g_unloading) {
                timer.Stop();
            }
        };
    TrackRevoker(button, button.PointerExited(winrt::auto_revoke, stopTimer));
    TrackRevoker(button, button.PointerCanceled(winrt::auto_revoke, stopTimer));
}

// Create a weak-referenced callback that opens an AppBarButton's Flyout once
static std::function<void()> MakeShowFlyoutAction(
    winrt::Microsoft::UI::Xaml::Controls::AppBarButton const& button) {
    return [weakButton = winrt::make_weak(button)]() {
        UiCallScope scope;
        auto btn = weakButton.get();
        if (!btn || g_unloading) {
            return;
        }
        if (auto flyout = btn.Flyout(); flyout && !flyout.IsOpen()) {
            flyout.ShowAt(btn);
        }
    };
}

// Instantiate a tagged AppBarButton with tooltip, icon, and label configuration
static winrt::Microsoft::UI::Xaml::Controls::AppBarButton CreateBareButton(
    int index,
    std::wstring const& tooltip,
    std::wstring const& labelText,
    winrt::Microsoft::UI::Xaml::Controls::IconElement const& icon,
    bool showLabel = false) {
    std::wstring name = kButtonNamePrefix;
    name += L'_';
    name += std::to_wstring(index);

    winrt::Microsoft::UI::Xaml::Controls::AppBarButton button;
    button.Name(name.c_str());

    std::wstring displayLabel = labelText.empty() ? tooltip : labelText;
    button.Label(displayLabel.c_str());
    button.LabelPosition(showLabel ? winrt::Microsoft::UI::Xaml::Controls::
                                         CommandBarLabelPosition::Default
                                   : winrt::Microsoft::UI::Xaml::Controls::
                                         CommandBarLabelPosition::Collapsed);
    button.Icon(icon);

    if (!tooltip.empty()) {
        winrt::Microsoft::UI::Xaml::Controls::ToolTipService::SetToolTip(
            button, winrt::box_value(winrt::hstring{tooltip}));
    }

    return button;
}

// Create the compact quick-access Settings gear button launching the offline
// Settings GUI
static winrt::Microsoft::UI::Xaml::Controls::AppBarButton
CreateSettingsGearButton() {
    std::wstring name = kButtonNamePrefix + L"_Settings";

    winrt::Microsoft::UI::Xaml::Controls::AppBarButton button;
    button.Name(name.c_str());
    button.Label(L"Command Bar Settings");
    button.LabelPosition(winrt::Microsoft::UI::Xaml::Controls::
                             CommandBarLabelPosition::Collapsed);
    button.Icon(CreateGlyphIcon(L"\uE713"));

    winrt::Microsoft::UI::Xaml::Controls::ToolTipService::SetToolTip(
        button, winrt::box_value(winrt::hstring{L"Command Bar Settings"}));

    TrackRevoker(
        button,
        button.Click(
            winrt::auto_revoke,
            [](winrt::Windows::Foundation::IInspectable const& sender,
               winrt::Microsoft::UI::Xaml::RoutedEventArgs const&) {
                UiCallScope scope;
                if (g_unloading) {
                    return;
                }
                HWND hWnd = nullptr;
                if (auto element =
                        sender.try_as<
                            winrt::Microsoft::UI::Xaml::FrameworkElement>()) {
                    hWnd = GetExplorerWindowForElement(element);
                }
                OpenSettingsGui(hWnd);
            }));

    return button;
}

// Create a clickable single-action toolbar AppBarButton
static winrt::Microsoft::UI::Xaml::Controls::AppBarButton CreateActionButton(
    ActionItem const& item,
    int index,
    winrt::Microsoft::UI::Xaml::ElementTheme theme) {
    std::wstring displayLabel = item.GetDisplayLabel();
    ExplorerContext emptyCtx;
    std::wstring fullResolved = (displayLabel.find(L'%') != std::wstring::npos)
                                    ? ResolveLabelTokens(displayLabel, emptyCtx)
                                    : displayLabel;
    std::wstring displayResolved =
        TruncateWithEllipsis(fullResolved, kMaxToolbarLabelLength);

    winrt::Microsoft::UI::Xaml::Controls::AppBarButton button =
        CreateBareButton(index, fullResolved, displayResolved,
                         MakeCommandButtonIcon(item, theme), item.showLabel);

    TrackRevoker(
        button,
        button.Click(
            winrt::auto_revoke,
            [item](winrt::Windows::Foundation::IInspectable const& sender,
                   winrt::Microsoft::UI::Xaml::RoutedEventArgs const&) {
                UiCallScope scope;
                if (g_unloading) {
                    return;
                }
                if (auto element =
                        sender.try_as<
                            winrt::Microsoft::UI::Xaml::FrameworkElement>()) {
                    OnActionInvoked(element, item);
                }
            }));

    return button;
}

// Runtime context passed while populating nested WinUI MenuFlyout hierarchies
struct MenuBuildContext {
    HWND hExplorerWnd = nullptr;
    IShellView* shellView = nullptr;
    winrt::weak_ref<winrt::Microsoft::UI::Xaml::Controls::AppBarButton>
        weakButton;
    winrt::Microsoft::UI::Xaml::ElementTheme theme =
        winrt::Microsoft::UI::Xaml::ElementTheme::Default;
    std::shared_ptr<std::vector<std::shared_ptr<HostedShellMenuSession>>>
        activeSessions;
};

static size_t AppendMenuEntries(
    std::vector<ActionItem> const& items,
    winrt::Windows::Foundation::Collections::IVector<
        winrt::Microsoft::UI::Xaml::Controls::MenuFlyoutItemBase> const& target,
    MenuBuildContext const& buildCtx);

// Build a MenuFlyoutItem or MenuFlyoutSubItem (supporting nested shell:clsid
// submenus)
static winrt::Microsoft::UI::Xaml::Controls::MenuFlyoutItemBase CreateMenuEntry(
    ActionItem const& item,
    MenuBuildContext const& buildCtx) {
    std::wstring fullLabel = item.GetDisplayLabel();
    std::wstring displayLabel =
        TruncateWithEllipsis(fullLabel, kMaxMenuItemLabelLength);

    CLSID shellClsid{};
    bool hasShellHost = TryExtractShellClsid(item.command, &shellClsid);

    if (hasShellHost || (item.isMenu && !item.subItems.empty())) {
        winrt::Microsoft::UI::Xaml::Controls::MenuFlyoutSubItem subMenu;
        subMenu.Text(displayLabel.c_str());
        subMenu.IsEnabled(item.isEnabled);
        if (displayLabel != fullLabel) {
            winrt::Microsoft::UI::Xaml::Controls::ToolTipService::SetToolTip(
                subMenu, winrt::box_value(winrt::hstring{fullLabel}));
        }
        if (!item.hideIcon) {
            if (auto icon = TryCreateIconElement(item.icon, item.command,
                                                 buildCtx.theme)) {
                subMenu.Icon(icon);
            }
        }

        size_t nativeCount = 0;
        if (hasShellHost && item.isEnabled && buildCtx.shellView) {
            if (auto session = PopulateHostedShellMenu(
                    shellClsid, buildCtx.hExplorerWnd, buildCtx.shellView,
                    subMenu.Items(), buildCtx.theme, &nativeCount)) {
                if (buildCtx.activeSessions) {
                    buildCtx.activeSessions->push_back(std::move(session));
                }
            }
        }

        if (!item.subItems.empty()) {
            if (nativeCount > 0) {
                subMenu.Items().Append(winrt::Microsoft::UI::Xaml::Controls::
                                           MenuFlyoutSeparator());
            }
            size_t staticCount =
                AppendMenuEntries(item.subItems, subMenu.Items(), buildCtx);
            if (staticCount == 0 && nativeCount > 0 &&
                subMenu.Items().Size() > 0) {
                if (subMenu.Items()
                        .GetAt(subMenu.Items().Size() - 1)
                        .try_as<winrt::Microsoft::UI::Xaml::Controls::
                                    MenuFlyoutSeparator>()) {
                    subMenu.Items().RemoveAtEnd();
                }
            }
        }

        if (subMenu.Items().Size() == 0) {
            if (!item.isEnabled) {
                return subMenu;
            }
            return nullptr;
        }
        return subMenu;
    }

    winrt::Microsoft::UI::Xaml::Controls::MenuFlyoutItem menuItem;
    menuItem.Text(displayLabel.c_str());
    menuItem.IsEnabled(item.isEnabled);
    if (displayLabel != fullLabel) {
        winrt::Microsoft::UI::Xaml::Controls::ToolTipService::SetToolTip(
            menuItem, winrt::box_value(winrt::hstring{fullLabel}));
    }
    if (!item.hideIcon) {
        if (auto icon =
                TryCreateIconElement(item.icon, item.command, buildCtx.theme)) {
            menuItem.Icon(icon);
        }
    }

    auto weakButton = buildCtx.weakButton;
    TrackRevoker(
        menuItem,
        menuItem.Click(winrt::auto_revoke,
                       [item, weakButton](
                           winrt::Windows::Foundation::IInspectable const&,
                           winrt::Microsoft::UI::Xaml::RoutedEventArgs const&) {
                           UiCallScope scope;
                           if (g_unloading) {
                               return;
                           }
                           if (auto button = weakButton.get()) {
                               OnActionInvoked(button, item);
                           }
                       }));

    return menuItem;
}

// Populate a MenuFlyout vector while deduplicating leading, trailing, and
// double separators
static size_t AppendMenuEntries(
    std::vector<ActionItem> const& items,
    winrt::Windows::Foundation::Collections::IVector<
        winrt::Microsoft::UI::Xaml::Controls::MenuFlyoutItemBase> const& target,
    MenuBuildContext const& buildCtx) {
    size_t appendedCount = 0;
    bool pendingSeparator = false;

    auto hasPriorNonSeparator = [&]() -> bool {
        uint32_t sz = target.Size();
        if (sz == 0) {
            return false;
        }
        return !target.GetAt(sz - 1)
                    .try_as<winrt::Microsoft::UI::Xaml::Controls::
                                MenuFlyoutSeparator>();
    };

    for (auto const& item : items) {
        if (item.separatorBefore &&
            (appendedCount > 0 || hasPriorNonSeparator())) {
            pendingSeparator = true;
        }

        auto entry = CreateMenuEntry(item, buildCtx);
        if (!entry) {
            continue;
        }

        if (pendingSeparator && hasPriorNonSeparator()) {
            target.Append(
                winrt::Microsoft::UI::Xaml::Controls::MenuFlyoutSeparator());
        }
        pendingSeparator = false;

        target.Append(entry);
        appendedCount++;

        if (item.separatorAfter) {
            pendingSeparator = true;
        }
    }

    return appendedCount;
}

// Check recursively whether any item in a menu tree uses tokens, filters, or
// shell:clsid hosting
static bool SubTreeNeedsDynamicRefresh(std::vector<ActionItem> const& items) {
    for (const auto& sub : items) {
        std::wstring trimmedFilter =
            TrimWhitespaceAndQuotes(sub.matchExtensions);
        if (sub.GetDisplayLabel().find(L'%') != std::wstring::npos ||
            (!trimmedFilter.empty() && trimmedFilter != L"*") ||
            IsShellClsidCommand(sub.command) ||
            SubTreeNeedsDynamicRefresh(sub.subItems)) {
            return true;
        }
    }
    return false;
}

// Filter sub-items by matchExtensions and resolve live label tokens prior to
// flyout open
static std::vector<ActionItem> FilterAndResolveSubTree(
    std::vector<ActionItem> const& items,
    ExplorerContext const& ctx,
    SelectionSummary const& summary,
    bool disabledInsteadOfHidden) {
    std::vector<ActionItem> result;
    result.reserve(items.size());

    for (const auto& entry : items) {
        bool matches =
            ItemMatchesExtensionFilter(entry.matchExtensions, summary);
        if (!matches && !disabledInsteadOfHidden) {
            continue;
        }

        ActionItem resolved = entry;
        resolved.isEnabled = matches;

        std::wstring rawLabel = entry.GetDisplayLabel();
        if (rawLabel.find(L'%') != std::wstring::npos) {
            resolved.labelText = ResolveLabelTokens(rawLabel, ctx);
        }

        bool hasShellHost = IsShellClsidCommand(entry.command);
        if (!entry.subItems.empty()) {
            resolved.subItems = FilterAndResolveSubTree(
                entry.subItems, ctx, summary, disabledInsteadOfHidden);
            if (resolved.subItems.empty() && !hasShellHost) {
                if (disabledInsteadOfHidden) {
                    resolved.isEnabled = false;
                } else {
                    continue;
                }
            }
        }

        result.push_back(std::move(resolved));
    }

    return result;
}

// Append a disabled placeholder entry when a dynamic or shell-hosted menu has
// no items
static void AppendEmptyMenuPlaceholder(
    winrt::Windows::Foundation::Collections::IVector<
        winrt::Microsoft::UI::Xaml::Controls::MenuFlyoutItemBase> const&
        target) {
    winrt::Microsoft::UI::Xaml::Controls::MenuFlyoutItem placeholder;
    placeholder.Text(L"No actions available");
    placeholder.IsEnabled(false);
    target.Append(placeholder);
}

// Create a dropdown menu toolbar button supporting shell:clsid hosting and
// filtered sub-items
static winrt::Microsoft::UI::Xaml::Controls::AppBarButton CreateMenuButton(
    ActionItem const& item,
    int index,
    bool openOnHover,
    int hoverDelayMs,
    winrt::Microsoft::UI::Xaml::ElementTheme theme) {
    static constexpr const WCHAR* kMenuArrow = L"\u25BE";

    std::wstring displayLabel = item.GetDisplayLabel();
    ExplorerContext emptyCtx;
    std::wstring fullResolved = (displayLabel.find(L'%') != std::wstring::npos)
                                    ? ResolveLabelTokens(displayLabel, emptyCtx)
                                    : displayLabel;

    std::wstring truncatedDisplay =
        TruncateWithEllipsis(fullResolved, kMaxToolbarLabelLength);

    std::wstring finalLabel = (item.showLabel && !truncatedDisplay.empty())
                                  ? (truncatedDisplay + L" " + kMenuArrow)
                                  : std::wstring(kMenuArrow);

    winrt::Microsoft::UI::Xaml::Controls::AppBarButton button =
        CreateBareButton(index, fullResolved, finalLabel,
                         MakeCommandButtonIcon(item, theme), true);

    auto weakButton = winrt::make_weak(button);

    winrt::Microsoft::UI::Xaml::Controls::MenuFlyout menu;
    menu.Placement(winrt::Microsoft::UI::Xaml::Controls::Primitives::
                       FlyoutPlacementMode::BottomEdgeAlignedLeft);

    CLSID rootShellClsid{};
    bool hasRootShellHost = TryExtractShellClsid(item.command, &rootShellClsid);
    bool needsDynamicRefresh =
        hasRootShellHost || SubTreeNeedsDynamicRefresh(item.subItems);

    auto activeSessions = std::make_shared<
        std::vector<std::shared_ptr<HostedShellMenuSession>>>();

    auto ensureMenuEntries =
        [subItems = item.subItems, weakButton, hasRootShellHost, rootShellClsid,
         needsDynamicRefresh, activeSessions](
            winrt::Microsoft::UI::Xaml::Controls::MenuFlyout const& flyout) {
            UiCallScope scope;
            if (g_unloading || !flyout) {
                return;
            }
            try {
                if (flyout.Items().Size() > 0 && !needsDynamicRefresh) {
                    return;
                }

                winrt::Microsoft::UI::Xaml::ElementTheme currentTheme =
                    winrt::Microsoft::UI::Xaml::ElementTheme::Default;
                HWND hWnd = nullptr;
                if (auto btn = weakButton.get()) {
                    currentTheme = btn.ActualTheme();
                    hWnd = GetExplorerWindowForElement(btn);
                }

                bool disabledInsteadOfHidden = false;
                {
                    std::lock_guard<std::mutex> lock(g_settings.mutex);
                    disabledInsteadOfHidden =
                        g_settings.disabledInsteadOfHidden;
                }

                flyout.Items().Clear();
                activeSessions->clear();

                winrt::com_ptr<IShellView> activeView;
                ExplorerContext ctx;
                SelectionSummary summary;
                if (needsDynamicRefresh && hWnd) {
                    activeView = GetActiveShellView(hWnd);
                    if (activeView) {
                        ctx = GetLightweightContextFromView(activeView.get());
                        summary = SummarizeSelection(activeView.get());
                    }
                }

                size_t nativeAppended = 0;
                if (hasRootShellHost && activeView) {
                    if (auto session = PopulateHostedShellMenu(
                            rootShellClsid, hWnd, activeView.get(),
                            flyout.Items(), currentTheme, &nativeAppended)) {
                        activeSessions->push_back(std::move(session));
                    }
                }

                std::vector<ActionItem> resolvedList =
                    needsDynamicRefresh
                        ? FilterAndResolveSubTree(subItems, ctx, summary,
                                                  disabledInsteadOfHidden)
                        : subItems;

                if (!resolvedList.empty()) {
                    if (nativeAppended > 0) {
                        flyout.Items().Append(
                            winrt::Microsoft::UI::Xaml::Controls::
                                MenuFlyoutSeparator());
                    }

                    MenuBuildContext buildCtx{hWnd, activeView.get(),
                                              weakButton, currentTheme,
                                              activeSessions};
                    size_t staticAppended = AppendMenuEntries(
                        resolvedList, flyout.Items(), buildCtx);

                    if (staticAppended == 0 && nativeAppended > 0 &&
                        flyout.Items().Size() > 0) {
                        if (flyout.Items()
                                .GetAt(flyout.Items().Size() - 1)
                                .try_as<winrt::Microsoft::UI::Xaml::Controls::
                                            MenuFlyoutSeparator>()) {
                            flyout.Items().RemoveAtEnd();
                        }
                    }
                }

                if (flyout.Items().Size() == 0) {
                    AppendEmptyMenuPlaceholder(flyout.Items());
                }
            } catch (...) {
                Wh_Log(L"Error %08X", winrt::to_hresult().value);
            }
        };

    TrackRevoker(
        menu,
        menu.Opening(
            winrt::auto_revoke,
            [ensureMenuEntries](
                winrt::Windows::Foundation::IInspectable const& sender,
                winrt::Windows::Foundation::IInspectable const&) {
                ensureMenuEntries(
                    sender.try_as<
                        winrt::Microsoft::UI::Xaml::Controls::MenuFlyout>());
            }));

    if (needsDynamicRefresh) {
        TrackRevoker(
            menu,
            menu.Closed(
                winrt::auto_revoke,
                [activeSessions](
                    winrt::Windows::Foundation::IInspectable const& sender,
                    winrt::Windows::Foundation::IInspectable const&) {
                    UiCallScope scope;
                    if (g_unloading || activeSessions->empty()) {
                        return;
                    }
                    auto flyout = sender.try_as<
                        winrt::Microsoft::UI::Xaml::Controls::MenuFlyout>();
                    if (!flyout) {
                        activeSessions->clear();
                        return;
                    }
                    auto weakFlyout = winrt::make_weak(flyout);
                    auto dispatcher = winrt::Microsoft::UI::Dispatching::
                        DispatcherQueue::GetForCurrentThread();
                    if (!dispatcher) {
                        activeSessions->clear();
                        return;
                    }
                    auto pending = std::make_shared<PendingDispatchScope>();
                    dispatcher.TryEnqueue(
                        [weakFlyout, activeSessions, pending]() {
                            UiCallScope innerScope;
                            if (auto f = weakFlyout.get()) {
                                if (!f.IsOpen()) {
                                    try {
                                        f.Items().Clear();
                                    } catch (...) {
                                    }
                                    activeSessions->clear();
                                }
                            } else {
                                activeSessions->clear();
                            }
                        });
                }));
    }

    button.Flyout(menu);
    if (openOnHover) {
        SetUpOpenOnHover(button, hoverDelayMs, MakeShowFlyoutAction(button));
    }
    return button;
}

// Inject configured custom buttons, menus, separators, and optional Settings
// gear button
static void EnsureActionButtons(
    winrt::Microsoft::UI::Xaml::Controls::CommandBar const& commandBar) {
    if (g_unloading || HasOurElements(commandBar)) {
        return;
    }

    bool openMenuOnHover;
    int menuHoverDelay;
    bool showSettingsButton;
    std::vector<ActionItem> items;
    {
        std::lock_guard<std::mutex> lock(g_settings.mutex);
        openMenuOnHover = g_settings.openMenuOnHover;
        menuHoverDelay = g_settings.menuHoverDelay;
        showSettingsButton = g_settings.showSettingsButton;
        items = g_settings.items;
    }

    if (items.empty() && !showSettingsButton) {
        return;
    }

    Wh_Log(L"Adding %zu items%s to command bar", items.size(),
           showSettingsButton ? L" (+ Settings button)" : L"");
    auto commands = commandBar.PrimaryCommands();
    winrt::Microsoft::UI::Xaml::ElementTheme theme = commandBar.ActualTheme();

    // Guard PrimaryCommands mutations to prevent self-triggering VectorChanged
    // loops
    g_modifyingCommandsDepth++;
    try {
        auto insertSeparatorSafe = [&](uint32_t& index,
                                       const std::wstring& name) {
            winrt::Microsoft::UI::Xaml::Controls::AppBarSeparator separator;
            separator.Name(name.c_str());
            commands.InsertAt(index++, separator);
        };

        auto appendSeparatorSafe = [&](const std::wstring& name) {
            if (commands.Size() == 0) {
                return;
            }
            winrt::Microsoft::UI::Xaml::Controls::AppBarSeparator separator;
            separator.Name(name.c_str());
            commands.Append(separator);
        };

        if (commandBar.Name() == L"FileExplorerSecondaryCommandBar") {
            uint32_t insertIndex = 0;
            for (size_t i = 0; i < items.size(); i++) {
                auto const& item = items[i];

                if (item.separatorBefore) {
                    insertSeparatorSafe(
                        insertIndex,
                        kButtonNamePrefix + L"_SepPre_" + std::to_wstring(i));
                }

                if (IsDropdownMenuItem(item)) {
                    commands.InsertAt(
                        insertIndex++,
                        CreateMenuButton(item, static_cast<int>(i),
                                         openMenuOnHover, menuHoverDelay,
                                         theme));
                } else {
                    commands.InsertAt(
                        insertIndex++,
                        CreateActionButton(item, static_cast<int>(i), theme));
                }

                if (item.separatorAfter) {
                    insertSeparatorSafe(
                        insertIndex,
                        kButtonNamePrefix + L"_Sep_" + std::to_wstring(i));
                }
            }

            if (showSettingsButton) {
                commands.InsertAt(insertIndex++, CreateSettingsGearButton());
            }
        } else {
            for (size_t i = 0; i < items.size(); i++) {
                auto const& item = items[i];

                if (item.separatorBefore) {
                    appendSeparatorSafe(kButtonNamePrefix + L"_SepPre_" +
                                        std::to_wstring(i));
                }

                if (IsDropdownMenuItem(item)) {
                    commands.Append(CreateMenuButton(item, static_cast<int>(i),
                                                     openMenuOnHover,
                                                     menuHoverDelay, theme));
                } else {
                    commands.Append(
                        CreateActionButton(item, static_cast<int>(i), theme));
                }

                if (item.separatorAfter) {
                    appendSeparatorSafe(kButtonNamePrefix + L"_Sep_" +
                                        std::to_wstring(i));
                }
            }

            if (showSettingsButton) {
                commands.Append(CreateSettingsGearButton());
            }
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
    }
    g_modifyingCommandsDepth--;
}

// Refresh custom button visibility, enabled state, separators, and dynamic
// labels in O(C)
static void UpdateDynamicButtonStates(
    winrt::Microsoft::UI::Xaml::Controls::CommandBar const& commandBar,
    HWND hExplorerWnd,
    const ExplorerContext* optContext = nullptr) {
    if (g_unloading || !commandBar) {
        return;
    }

    if (!hExplorerWnd) {
        hExplorerWnd = GetExplorerWindowForElement(commandBar);
    }
    if (!hExplorerWnd) {
        return;
    }

    ExplorerContext localContext;
    if (!optContext) {
        if (auto sv = GetActiveShellView(hExplorerWnd)) {
            localContext = GetLightweightContextFromView(sv.get());
        }
    }
    const ExplorerContext& context = optContext ? *optContext : localContext;

    SelectionSummary summary = SummarizeSelection(context.shellView.get());

    struct ItemSnapshot {
        std::wstring rawLabel;
        std::wstring matchExtensions;
        bool isDropdown;
        bool showLabel;
    };

    bool disabledInsteadOfHidden;
    std::vector<ItemSnapshot> itemSnapshots;
    {
        std::lock_guard<std::mutex> lock(g_settings.mutex);
        disabledInsteadOfHidden = g_settings.disabledInsteadOfHidden;
        itemSnapshots.reserve(g_settings.items.size());
        for (const auto& itm : g_settings.items) {
            itemSnapshots.push_back({itm.GetDisplayLabel(), itm.matchExtensions,
                                     IsDropdownMenuItem(itm), itm.showLabel});
        }
    }

    auto commands = commandBar.PrimaryCommands();
    uint32_t count = commands.Size();

    struct CustomButtonRef {
        winrt::Microsoft::UI::Xaml::Controls::AppBarButton button{nullptr};
        int itemIndex = -1;
    };
    std::vector<CustomButtonRef> ourButtons;
    std::unordered_map<std::wstring,
                       winrt::Microsoft::UI::Xaml::FrameworkElement>
        ourSeparators;

    for (uint32_t i = 0; i < count; i++) {
        auto cmd = commands.GetAt(i);
        auto element =
            cmd.try_as<winrt::Microsoft::UI::Xaml::FrameworkElement>();
        if (!element) {
            continue;
        }

        std::wstring name{element.Name()};
        if (!name.starts_with(kButtonNamePrefix)) {
            continue;
        }

        if (auto button =
                cmd.try_as<
                    winrt::Microsoft::UI::Xaml::Controls::AppBarButton>()) {
            size_t underscore = name.rfind(L'_');
            int idx = -1;
            if (underscore != std::wstring::npos &&
                TryParseNonNegativeInt(
                    std::wstring_view(name).substr(underscore + 1), &idx)) {
                ourButtons.push_back({std::move(button), idx});
            }
        } else if (cmd.try_as<winrt::Microsoft::UI::Xaml::Controls::
                                  AppBarSeparator>()) {
            ourSeparators.emplace(std::move(name), std::move(element));
        }
    }

    for (const auto& btnRef : ourButtons) {
        if (btnRef.itemIndex < 0 ||
            static_cast<size_t>(btnRef.itemIndex) >= itemSnapshots.size()) {
            continue;
        }

        const auto& item = itemSnapshots[static_cast<size_t>(btnRef.itemIndex)];
        const auto& button = btnRef.button;
        bool isVisible =
            ItemMatchesExtensionFilter(item.matchExtensions, summary);

        if (item.rawLabel.find(L'%') != std::wstring::npos) {
            std::wstring fullResolved =
                ResolveLabelTokens(item.rawLabel, context);
            std::wstring displayResolved =
                TruncateWithEllipsis(fullResolved, kMaxToolbarLabelLength);

            if (item.isDropdown) {
                if (item.showLabel && !displayResolved.empty()) {
                    displayResolved += L" \u25BE";
                } else {
                    displayResolved = L"\u25BE";
                }
                button.Label(displayResolved.c_str());
                button.LabelPosition(winrt::Microsoft::UI::Xaml::Controls::
                                         CommandBarLabelPosition::Default);
            } else {
                button.Label(displayResolved.c_str());
                button.LabelPosition(
                    item.showLabel ? winrt::Microsoft::UI::Xaml::Controls::
                                         CommandBarLabelPosition::Default
                                   : winrt::Microsoft::UI::Xaml::Controls::
                                         CommandBarLabelPosition::Collapsed);
            }
            winrt::Microsoft::UI::Xaml::Controls::ToolTipService::SetToolTip(
                button, winrt::box_value(winrt::hstring{fullResolved}));
        }

        auto targetVis =
            (disabledInsteadOfHidden || isVisible)
                ? winrt::Microsoft::UI::Xaml::Visibility::Visible
                : winrt::Microsoft::UI::Xaml::Visibility::Collapsed;
        button.Visibility(targetVis);
        button.IsEnabled(isVisible);

        std::wstring sepAfter =
            kButtonNamePrefix + L"_Sep_" + std::to_wstring(btnRef.itemIndex);
        std::wstring sepBefore =
            kButtonNamePrefix + L"_SepPre_" + std::to_wstring(btnRef.itemIndex);

        if (auto it = ourSeparators.find(sepAfter); it != ourSeparators.end()) {
            it->second.Visibility(targetVis);
        }
        if (auto it = ourSeparators.find(sepBefore);
            it != ourSeparators.end()) {
            it->second.Visibility(targetVis);
        }
    }

    // Collapse leading, trailing, and consecutive visible mod separators
    bool hasVisibleItemBefore = false;
    bool prevVisibleWasSeparator = false;
    winrt::Microsoft::UI::Xaml::UIElement lastVisibleOurSep{nullptr};

    for (uint32_t i = 0; i < count; i++) {
        auto cmd = commands.GetAt(i);
        auto ui = cmd.try_as<winrt::Microsoft::UI::Xaml::UIElement>();
        if (!ui || ui.Visibility() !=
                       winrt::Microsoft::UI::Xaml::Visibility::Visible) {
            continue;
        }

        bool isSep = static_cast<bool>(
            cmd.try_as<
                winrt::Microsoft::UI::Xaml::Controls::AppBarSeparator>());
        bool isOurs = IsOurElement(cmd);

        if (isSep) {
            if (isOurs && (!hasVisibleItemBefore || prevVisibleWasSeparator)) {
                ui.Visibility(
                    winrt::Microsoft::UI::Xaml::Visibility::Collapsed);
                continue;
            }
            if (!isOurs && lastVisibleOurSep && prevVisibleWasSeparator) {
                lastVisibleOurSep.Visibility(
                    winrt::Microsoft::UI::Xaml::Visibility::Collapsed);
            }
            lastVisibleOurSep = isOurs ? ui : nullptr;
            prevVisibleWasSeparator = true;
        } else {
            hasVisibleItemBefore = true;
            prevVisibleWasSeparator = false;
            lastVisibleOurSep = nullptr;
        }
    }

    if (lastVisibleOurSep) {
        lastVisibleOurSep.Visibility(
            winrt::Microsoft::UI::Xaml::Visibility::Collapsed);
    }
}

// Remove all mod-injected controls, release flyout COM refs, and restore label
// position
static void RemoveOurButtons(
    winrt::Microsoft::UI::Xaml::Controls::CommandBar const& commandBar,
    CommandBarEntry* pEntry = nullptr) {
    g_modifyingCommandsDepth++;
    try {
        auto commands = commandBar.PrimaryCommands();
        for (uint32_t i = commands.Size(); i > 0; i--) {
            auto command = commands.GetAt(i - 1);
            if (!IsOurElement(command)) {
                continue;
            }

            if (auto button =
                    command.try_as<
                        winrt::Microsoft::UI::Xaml::Controls::AppBarButton>()) {
                if (auto flyout = button.Flyout()) {
                    try {
                        flyout.Hide();
                        if (auto menuFlyout =
                                flyout.try_as<winrt::Microsoft::UI::Xaml::
                                                  Controls::MenuFlyout>()) {
                            menuFlyout.Items().Clear();
                        }
                    } catch (...) {
                        Wh_Log(L"Error %08X", winrt::to_hresult().value);
                    }
                }
            }
            commands.RemoveAt(i - 1);
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
    }
    g_modifyingCommandsDepth--;

    if (!pEntry) {
        for (auto& ent : g_entries) {
            if (ent.commandBar.get() == commandBar) {
                pEntry = &ent;
                break;
            }
        }
    }

    if (pEntry && pEntry->hasModifiedDefaultLabelPosition) {
        try {
            commandBar.DefaultLabelPosition(
                pEntry->originalDefaultLabelPosition);
        } catch (...) {
        }
        pEntry->hasModifiedDefaultLabelPosition = false;
    }
}

// Start a 250ms zero-I/O DispatcherTimer tracking tab switches, selection
// swaps, and F2 renames
static void StartSelectionTimerIfNeeded(
    CommandBarEntry& entry,
    winrt::Microsoft::UI::Xaml::Controls::CommandBar const& commandBar) {
    if (entry.selectionTimer || g_unloading) {
        return;
    }

    bool placeOnSecondary;
    bool hasFilters = false;
    bool anyLabelHasTokens = false;
    {
        std::lock_guard<std::mutex> lock(g_settings.mutex);
        placeOnSecondary = g_settings.placeOnSecondaryBar;
        for (const auto& itm : g_settings.items) {
            std::wstring trimmedFilter =
                TrimWhitespaceAndQuotes(itm.matchExtensions);
            if (!trimmedFilter.empty() && trimmedFilter != L"*") {
                hasFilters = true;
            }
            if (itm.GetDisplayLabel().find(L'%') != std::wstring::npos) {
                hasFilters = true;
                anyLabelHasTokens = true;
            }
        }
    }

    bool isOurTargetBar =
        placeOnSecondary
            ? (commandBar.Name() == L"FileExplorerSecondaryCommandBar")
            : (commandBar.Name() == L"FileExplorerCommandBar");

    if (!isOurTargetBar || !hasFilters) {
        return;
    }

    winrt::Microsoft::UI::Xaml::DispatcherTimer selectionTimer;
    selectionTimer.Interval(std::chrono::milliseconds(250));

    auto weakBar = winrt::make_weak(commandBar);

    auto timerToken = selectionTimer.Tick(
        [weakBar, anyLabelHasTokens](
            winrt::Windows::Foundation::IInspectable const&,
            winrt::Windows::Foundation::IInspectable const&) {
            UiCallScope scope;
            if (g_unloading) {
                return;
            }

            auto cb = weakBar.get();
            if (!cb) {
                return;
            }

            HWND hWnd = GetExplorerWindowForElement(cb);
            if (!hWnd || !IsWindowVisible(hWnd) || IsIconic(hWnd)) {
                return;
            }

            HWND hForeground = GetForegroundWindow();
            if (hForeground != hWnd &&
                GetAncestor(hForeground, GA_ROOTOWNER) != hWnd) {
                return;
            }

            CommandBarEntry* currentEntry = nullptr;
            for (auto& ent : g_entries) {
                if (ent.commandBar.get() == cb) {
                    currentEntry = &ent;
                    break;
                }
            }
            if (!currentEntry) {
                return;
            }

            HWND hActiveTab = FindActiveTabWindow(hWnd);
            if (hActiveTab != currentEntry->cachedTabWnd ||
                !currentEntry->cachedBrowser) {
                auto browser = GetActiveShellBrowser(hWnd);

                currentEntry = nullptr;
                for (auto& ent : g_entries) {
                    if (ent.commandBar.get() == cb) {
                        currentEntry = &ent;
                        break;
                    }
                }
                if (!currentEntry) {
                    return;
                }

                currentEntry->cachedTabWnd = hActiveTab;
                currentEntry->cachedBrowser = std::move(browser);
                currentEntry->cachedShellView = nullptr;
                currentEntry->lastSelectionFingerprint.clear();
            }

            if (!currentEntry->cachedBrowser) {
                return;
            }

            winrt::com_ptr<IShellView> view;
            if (FAILED(currentEntry->cachedBrowser->QueryActiveShellView(
                    view.put())) ||
                !view) {
                currentEntry->cachedBrowser = nullptr;
                currentEntry->cachedShellView = nullptr;
                return;
            }

            auto fv = view.try_as<IFolderView>();
            int count = 0;
            int focused = -1;
            if (!fv || FAILED(fv->ItemCount(SVGIO_SELECTION, &count))) {
                return;
            }

            fv->GetFocusedItem(&focused);

            std::wstring fingerprint =
                ComputeSelectionFingerprint(view.get(), count);
            if (anyLabelHasTokens) {
                ExplorerContext folderProbe;
                PopulateFolderInfoFast(view.get(), folderProbe);
                fingerprint += L"#";
                fingerprint += folderProbe.folderDisplayName;
                fingerprint += L"#";
                fingerprint += folderProbe.folderPath;
            }

            if (view == currentEntry->cachedShellView &&
                count == currentEntry->lastSelectionCount &&
                focused == currentEntry->lastFocusedItem &&
                fingerprint == currentEntry->lastSelectionFingerprint) {
                return;
            }

            currentEntry->cachedShellView = view;
            currentEntry->lastSelectionCount = count;
            currentEntry->lastFocusedItem = focused;
            currentEntry->lastSelectionFingerprint = std::move(fingerprint);

            ExplorerContext ctx;
            if (anyLabelHasTokens) {
                ctx = GetLightweightContextFromView(view.get(), count);
            } else {
                ctx.shellView = view;
                ctx.selectionCount = static_cast<size_t>(count > 0 ? count : 0);
            }
            UpdateDynamicButtonStates(cb, hWnd, &ctx);
        });

    selectionTimer.Start();
    entry.selectionTimer = selectionTimer;
    entry.selectionTickToken = timerToken;
}

// Synchronize custom buttons, DefaultLabelPosition::Right on secondary bar, and
// system visibility
static void UpdateCommandBar(
    winrt::Microsoft::UI::Xaml::Controls::CommandBar const& commandBar) {
    if (g_unloading) {
        return;
    }

    bool placeOnSecondary;
    {
        std::lock_guard<std::mutex> lock(g_settings.mutex);
        placeOnSecondary = g_settings.placeOnSecondaryBar;
    }

    if (commandBar.Name() == L"FileExplorerCommandBar") {
        if (!placeOnSecondary) {
            EnsureActionButtons(commandBar);
        }
    } else if (commandBar.Name() == L"FileExplorerSecondaryCommandBar") {
        if (placeOnSecondary) {
            for (auto& ent : g_entries) {
                if (ent.commandBar.get() == commandBar) {
                    if (!ent.hasModifiedDefaultLabelPosition) {
                        try {
                            ent.originalDefaultLabelPosition =
                                commandBar.DefaultLabelPosition();
                            ent.hasModifiedDefaultLabelPosition = true;
                        } catch (...) {
                        }
                    }
                    break;
                }
            }
            try {
                commandBar.DefaultLabelPosition(
                    winrt::Microsoft::UI::Xaml::Controls::
                        CommandBarDefaultLabelPosition::Right);
            } catch (...) {
            }
            EnsureActionButtons(commandBar);
        }
    }

    ApplyDefaultButtonVisibility(commandBar);

    bool isOurBar =
        (placeOnSecondary &&
         commandBar.Name() == L"FileExplorerSecondaryCommandBar") ||
        (!placeOnSecondary && commandBar.Name() == L"FileExplorerCommandBar");
    if (isOurBar) {
        UpdateDynamicButtonStates(commandBar, nullptr);
    }
}

// Enqueue a coalesced CommandBar update on the UI DispatcherQueue protected by
// lifecycle guards
static void QueueCommandBarUpdate(
    winrt::weak_ref<winrt::Microsoft::UI::Xaml::Controls::CommandBar> const&
        weakCommandBar,
    bool fullUpdate) {
    if (g_unloading) {
        return;
    }
    auto commandBar = weakCommandBar.get();
    if (!commandBar) {
        return;
    }

    void* key = winrt::get_abi(commandBar);
    auto [it, inserted] = g_pendingUpdates.insert({key, fullUpdate});
    if (!inserted) {
        it->second = it->second || fullUpdate;
        return;
    }

    auto takePending = [key]() {
        bool full = false;
        auto mapIt = g_pendingUpdates.find(key);
        if (mapIt != g_pendingUpdates.end()) {
            full = mapIt->second;
            g_pendingUpdates.erase(mapIt);
        }
        return full;
    };

    auto dispatcherQueue = winrt::Microsoft::UI::Dispatching::DispatcherQueue::
        GetForCurrentThread();
    if (!dispatcherQueue) {
        takePending();
        return;
    }

    auto pending = std::make_shared<PendingDispatchScope>();
    if (!dispatcherQueue.TryEnqueue([weakCommandBar, takePending, pending]() {
            UiCallScope scope;
            bool full = takePending();
            if (g_unloading) {
                return;
            }
            if (auto cb = weakCommandBar.get()) {
                try {
                    if (full) {
                        UpdateCommandBar(cb);
                    } else {
                        ApplyDefaultButtonVisibility(cb);
                    }
                } catch (...) {
                    Wh_Log(L"Error %08X", winrt::to_hresult().value);
                }
            }
        })) {
        takePending();
    }
}

// Register a newly discovered CommandBar and attach theme, unload, and
// VectorChanged observers
static void OnCommandBarAdded(
    winrt::Microsoft::UI::Xaml::Controls::CommandBar const& commandBar) {
    if (g_unloading || !commandBar) {
        return;
    }

    for (auto it = g_entries.begin(); it != g_entries.end();) {
        if (!it->commandBar.get()) {
            StopSelectionTimer(*it);
            it = g_entries.erase(it);
        } else {
            ++it;
        }
    }

    for (auto& ent : g_entries) {
        if (ent.commandBar.get() == commandBar) {
            if (!ent.selectionTimer) {
                StartSelectionTimerIfNeeded(ent, commandBar);
            }
            UpdateCommandBar(commandBar);
            return;
        }
    }

    CommandBarEntry& entry = g_entries.emplace_back();
    entry.commandBar = winrt::make_weak(commandBar);

    TrackRevoker(
        commandBar,
        commandBar.ActualThemeChanged(
            winrt::auto_revoke,
            [](winrt::Microsoft::UI::Xaml::FrameworkElement const& sender,
               winrt::Windows::Foundation::IInspectable const&) {
                UiCallScope scope;
                if (g_unloading) {
                    return;
                }

                if (auto cb = sender.try_as<winrt::Microsoft::UI::Xaml::
                                                Controls::CommandBar>()) {
                    try {
                        RemoveOurButtons(cb);
                        UpdateCommandBar(cb);
                    } catch (...) {
                        Wh_Log(L"Error %08X", winrt::to_hresult().value);
                    }
                }
            }));

    TrackRevoker(
        commandBar,
        commandBar.Unloaded(
            winrt::auto_revoke,
            [](winrt::Windows::Foundation::IInspectable const& sender,
               winrt::Microsoft::UI::Xaml::RoutedEventArgs const&) {
                UiCallScope scope;
                auto cb = sender.try_as<
                    winrt::Microsoft::UI::Xaml::Controls::CommandBar>();
                for (auto& ent : g_entries) {
                    if (ent.commandBar.get() == cb) {
                        StopSelectionTimer(ent);
                        DetachVectorChangedObserver(ent);
                        break;
                    }
                }
            }));

    entry.vectorChangedToken = commandBar.PrimaryCommands().VectorChanged(
        [weakCommandBar = winrt::make_weak(commandBar)](
            winrt::Windows::Foundation::Collections::IObservableVector<
                winrt::Microsoft::UI::Xaml::Controls::
                    ICommandBarElement> const&,
            winrt::Windows::Foundation::Collections::
                IVectorChangedEventArgs const&) {
            UiCallScope scope;
            if (g_unloading || g_modifyingCommandsDepth > 0) {
                return;
            }
            QueueCommandBarUpdate(weakCommandBar, false);
        });
    entry.hasVectorChangedToken = true;

    StartSelectionTimerIfNeeded(entry, commandBar);
    UpdateCommandBar(commandBar);
}

// Tear down all timers, revokers, custom buttons, and system overrides on the
// UI thread
static void RemoveButtonsForCurrentThread() {
    UnwatchManagedElementsForCurrentThread();
    StopHoverTimersForCurrentThread();
    RevokeHandlersForCurrentThread();

    std::vector<CommandBarEntry> taken;
    taken.swap(g_entries);

    for (auto& entry : taken) {
        StopSelectionTimer(entry);
        DetachVectorChangedObserver(entry);
        auto commandBar = entry.commandBar.get();
        if (!commandBar) {
            continue;
        }
        try {
            RemoveOurButtons(commandBar, &entry);
            ApplyDefaultButtonVisibility(commandBar, true);
        } catch (...) {
            Wh_Log(L"Error %08X", winrt::to_hresult().value);
        }
    }

    ForgetManagedElementsForCurrentThread();
    g_pendingUpdates.clear();
    g_threadScanned = false;
}

// Rebuild all custom buttons and re-apply updated system button settings on the
// UI thread
static void RefreshButtonsForCurrentThread() {
    UiCallScope scope;
    if (g_unloading) {
        return;
    }

    UnwatchManagedElementsForCurrentThread();
    StopHoverTimersForCurrentThread();
    RevokeHandlersForCurrentThread();

    std::vector<CommandBarEntry> taken;
    taken.swap(g_entries);

    std::vector<winrt::Microsoft::UI::Xaml::Controls::CommandBar> activeBars;
    for (auto& entry : taken) {
        StopSelectionTimer(entry);
        DetachVectorChangedObserver(entry);
        if (auto commandBar = entry.commandBar.get()) {
            try {
                RemoveOurButtons(commandBar, &entry);
                ApplyDefaultButtonVisibility(commandBar, true);
                activeBars.push_back(std::move(commandBar));
            } catch (...) {
                Wh_Log(L"Error %08X", winrt::to_hresult().value);
            }
        }
    }

    ForgetManagedElementsForCurrentThread();
    g_pendingUpdates.clear();

    for (auto const& commandBar : activeBars) {
        try {
            OnCommandBarAdded(commandBar);
        } catch (...) {
            Wh_Log(L"Error %08X", winrt::to_hresult().value);
        }
    }
}

// ============================================================================
// XAML Visual Tree Discovery & Thread Scan Scheduling
// ============================================================================

// Match the primary and secondary WinUI 3 File Explorer CommandBar element
// names
static bool IsTargetCommandBarName(std::wstring_view name) {
    return name == L"FileExplorerCommandBar" ||
           name == L"FileExplorerSecondaryCommandBar";
}

// Check if both primary and secondary CommandBars have already been located
static bool FoundAllCommandBars(
    std::vector<winrt::Microsoft::UI::Xaml::Controls::CommandBar> const&
        commandBars) {
    bool primary = false;
    bool secondary = false;
    for (auto const& commandBar : commandBars) {
        if (commandBar.Name() == L"FileExplorerCommandBar") {
            primary = true;
        } else if (commandBar.Name() == L"FileExplorerSecondaryCommandBar") {
            secondary = true;
        }
    }
    return primary && secondary;
}

// Traverse a XamlRoot visual tree up to depth 64 to locate File Explorer
// CommandBars
static void CollectCommandBars(
    winrt::Microsoft::UI::Xaml::DependencyObject const& root,
    int depth,
    std::vector<winrt::Microsoft::UI::Xaml::Controls::CommandBar>*
        commandBars) {
    if (depth > 64) {
        return;
    }
    int count =
        winrt::Microsoft::UI::Xaml::Media::VisualTreeHelper::GetChildrenCount(
            root);
    for (int i = 0; i < count; i++) {
        if (FoundAllCommandBars(*commandBars)) {
            return;
        }
        auto child =
            winrt::Microsoft::UI::Xaml::Media::VisualTreeHelper::GetChild(root,
                                                                          i);
        if (auto commandBar =
                child
                    .try_as<winrt::Microsoft::UI::Xaml::Controls::CommandBar>();
            commandBar && IsTargetCommandBarName(commandBar.Name())) {
            commandBars->push_back(std::move(commandBar));
            continue;
        }
        CollectCommandBars(child, depth + 1, commandBars);
    }
}

// Scan an element's XamlRoot visual tree and register discovered CommandBars
static void ScanXamlRootForCommandBars(
    winrt::Microsoft::UI::Xaml::UIElement const& element) try {
    if (g_unloading || !element) {
        return;
    }
    auto xamlRoot = element.XamlRoot();
    if (!xamlRoot) {
        return;
    }
    auto content = xamlRoot.Content();
    if (!content) {
        return;
    }

    std::vector<winrt::Microsoft::UI::Xaml::Controls::CommandBar> commandBars;
    CollectCommandBars(content, 0, &commandBars);
    for (auto const& commandBar : commandBars) {
        OnCommandBarAdded(commandBar);
    }
    if (!commandBars.empty()) {
        g_threadScanned = true;
    }
} catch (...) {
    Wh_Log(L"Error %08X", winrt::to_hresult().value);
}

// Enqueue an asynchronous XamlRoot visual tree scan guarded by lifecycle scopes
static void ScheduleXamlRootScan(
    winrt::Microsoft::UI::Xaml::UIElement const& element) try {
    if (g_unloading || !element) {
        return;
    }
    auto dispatcherQueue = winrt::Microsoft::UI::Dispatching::DispatcherQueue::
        GetForCurrentThread();
    if (!dispatcherQueue) {
        ScanXamlRootForCommandBars(element);
        return;
    }
    auto pending = std::make_shared<PendingDispatchScope>();
    dispatcherQueue.TryEnqueue(
        [weakElement = winrt::make_weak(element), pending]() {
            UiCallScope scope;
            if (g_unloading) {
                return;
            }
            if (auto el = weakElement.get()) {
                ScanXamlRootForCommandBars(el);
            }
        });
} catch (...) {
    Wh_Log(L"Error %08X", winrt::to_hresult().value);
}

// Return any live CommandBar weak reference already registered on the current
// UI thread
static winrt::Microsoft::UI::Xaml::Controls::CommandBar
GetKnownCommandBarForCurrentThread() {
    for (auto const& entry : g_entries) {
        if (auto commandBar = entry.commandBar.get()) {
            return commandBar;
        }
    }
    return nullptr;
}

// Discover CommandBars on the current UI thread starting from a known bar or
// focused element
static void ScanCurrentThreadForCommandBars() try {
    UiCallScope scope;
    if (g_unloading) {
        return;
    }
    if (auto knownCommandBar = GetKnownCommandBarForCurrentThread()) {
        ScanXamlRootForCommandBars(knownCommandBar);
        return;
    }
    auto focused =
        winrt::Microsoft::UI::Xaml::Input::FocusManager::GetFocusedElement();
    auto element = focused
                       ? focused.try_as<winrt::Microsoft::UI::Xaml::UIElement>()
                       : nullptr;
    if (!element) {
        Wh_Log(L"No XAML element to start from on thread %u",
               GetCurrentThreadId());
        return;
    }
    ScanXamlRootForCommandBars(element);
} catch (...) {
    Wh_Log(L"Error %08X", winrt::to_hresult().value);
}

// Enqueue a full current-thread XAML scan on the UI DispatcherQueue
static void ScheduleCurrentThreadScan() try {
    if (g_unloading) {
        return;
    }
    auto dispatcherQueue = winrt::Microsoft::UI::Dispatching::DispatcherQueue::
        GetForCurrentThread();
    if (!dispatcherQueue) {
        ScanCurrentThreadForCommandBars();
        return;
    }
    auto pending = std::make_shared<PendingDispatchScope>();
    dispatcherQueue.TryEnqueue([pending]() {
        UiCallScope scope;
        if (g_unloading) {
            return;
        }
        ScanCurrentThreadForCommandBars();
    });
} catch (...) {
    Wh_Log(L"Error %08X", winrt::to_hresult().value);
}

// ============================================================================
// FileExplorerExtensions.dll Symbol Hooks & LoadLibraryExW Interceptor
// ============================================================================

using CommandBarManager_CommandBar_t = void(WINAPI*)(void* pThis,
                                                     void* commandBar);
static CommandBarManager_CommandBar_t CommandBarManager_CommandBar_Original =
    nullptr;

// Intercept CommandBarManager::CommandBar assignment to inject buttons on
// initialization
static void WINAPI CommandBarManager_CommandBar_Hook(void* pThis,
                                                     void* commandBar) {
    UiCallScope scope;
    Wh_Log(L">");
    CommandBarManager_CommandBar_Original(pThis, commandBar);
    if (g_unloading || !commandBar) {
        return;
    }
    try {
        auto const& element = *reinterpret_cast<
            winrt::Microsoft::UI::Xaml::Controls::CommandBar const*>(
            commandBar);
        if (!element) {
            return;
        }
        Wh_Log(L"Command bar %s, thread %u", element.Name().c_str(),
               GetCurrentThreadId());
        OnCommandBarAdded(element);
        ScheduleXamlRootScan(element);
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
    }
}

using CommandBarControl_OnApplyTemplate_t = void(WINAPI*)(void* pThis);
static CommandBarControl_OnApplyTemplate_t
    CommandBarControl_OnApplyTemplate_Original = nullptr;
static CommandBarControl_OnApplyTemplate_t
    CommandBarControl_Wave1_OnApplyTemplate_Original = nullptr;

// Trigger a thread XAML scan when CommandBarControl applies its control
// template
static void WINAPI CommandBarControl_OnApplyTemplate_Hook(void* pThis) {
    UiCallScope scope;
    Wh_Log(L">");
    CommandBarControl_OnApplyTemplate_Original(pThis);
    if (!g_unloading) {
        ScheduleCurrentThreadScan();
    }
}

// Trigger a thread XAML scan when Wave1 CommandBarControl applies its template
static void WINAPI CommandBarControl_Wave1_OnApplyTemplate_Hook(void* pThis) {
    UiCallScope scope;
    Wh_Log(L">");
    CommandBarControl_Wave1_OnApplyTemplate_Original(pThis);
    if (!g_unloading) {
        ScheduleCurrentThreadScan();
    }
}

using CommandBarControl_GotFocusHandler_t = void(WINAPI*)(void* pThis,
                                                          void* sender,
                                                          void* args);
static CommandBarControl_GotFocusHandler_t
    CommandBarControl_GotFocusHandler_Original = nullptr;
static CommandBarControl_GotFocusHandler_t
    CommandBarControl_Wave1_GotFocusHandler_Original = nullptr;

// Fallback handler scanning the XamlRoot if a CommandBarControl gets focus
// before scan
static void HandleCommandBarControlGotFocus(void* sender) {
    UiCallScope scope;
    if (g_unloading || !sender) {
        return;
    }
    if (g_threadScanned && GetKnownCommandBarForCurrentThread()) {
        return;
    }
    try {
        auto const& inspectable =
            *reinterpret_cast<winrt::Windows::Foundation::IInspectable const*>(
                sender);
        if (auto element =
                inspectable
                    ? inspectable
                          .try_as<winrt::Microsoft::UI::Xaml::UIElement>()
                    : nullptr) {
            ScanXamlRootForCommandBars(element);
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
    }
}

// Hook CommandBarControlGotFocusHandler to catch un-scanned Explorer tabs
static void WINAPI CommandBarControl_GotFocusHandler_Hook(void* pThis,
                                                          void* sender,
                                                          void* args) {
    CommandBarControl_GotFocusHandler_Original(pThis, sender, args);
    HandleCommandBarControlGotFocus(sender);
}

// Hook Wave1 CommandBarControlGotFocusHandler to catch un-scanned Explorer tabs
static void WINAPI CommandBarControl_Wave1_GotFocusHandler_Hook(void* pThis,
                                                                void* sender,
                                                                void* args) {
    CommandBarControl_Wave1_GotFocusHandler_Original(pThis, sender, args);
    HandleCommandBarControlGotFocus(sender);
}

static std::atomic<bool> g_symbolsHooked{false};

enum class SymbolHookResult {
    Success,
    ResolutionFailed,
    NoSymbolFound,
};

// Resolve and register internal C++/WinRT symbols inside
// FileExplorerExtensions.dll
static SymbolHookResult HookFileExplorerExtensionsSymbols(HMODULE module) {
    WindhawkUtils::SYMBOL_HOOK fileExplorerExtensionsDllHooks[] = {
        {
            {
                LR"(public: void __cdecl winrt::FileExplorerExtensions::implementation::CommandBarManager::CommandBar(struct winrt::Microsoft::UI::Xaml::Controls::CommandBar const &))",
            },
            &CommandBarManager_CommandBar_Original,
            CommandBarManager_CommandBar_Hook,
            true,
        },
        {
            {
                LR"(public: void __cdecl winrt::FileExplorerExtensions::implementation::CommandBarControl::OnApplyTemplate(void))",
            },
            &CommandBarControl_OnApplyTemplate_Original,
            CommandBarControl_OnApplyTemplate_Hook,
            true,
        },
        {
            {
                LR"(public: void __cdecl winrt::FileExplorerExtensions::implementation::CommandBarControl_Wave1::OnApplyTemplate(void))",
            },
            &CommandBarControl_Wave1_OnApplyTemplate_Original,
            CommandBarControl_Wave1_OnApplyTemplate_Hook,
            true,
        },
        {
            {
                LR"(public: void __cdecl winrt::FileExplorerExtensions::implementation::CommandBarControl::CommandBarControlGotFocusHandler(struct winrt::Windows::Foundation::IInspectable const &,struct winrt::Microsoft::UI::Xaml::RoutedEventArgs const &))",
            },
            &CommandBarControl_GotFocusHandler_Original,
            CommandBarControl_GotFocusHandler_Hook,
            true,
        },
        {
            {
                LR"(public: void __cdecl winrt::FileExplorerExtensions::implementation::CommandBarControl_Wave1::CommandBarControlGotFocusHandler(struct winrt::Windows::Foundation::IInspectable const &,struct winrt::Microsoft::UI::Xaml::RoutedEventArgs const &))",
            },
            &CommandBarControl_Wave1_GotFocusHandler_Original,
            CommandBarControl_Wave1_GotFocusHandler_Hook,
            true,
        },
    };

    if (!HookSymbols(module, fileExplorerExtensionsDllHooks,
                     ARRAYSIZE(fileExplorerExtensionsDllHooks))) {
        Wh_Log(L"HookSymbols failed");
        return SymbolHookResult::ResolutionFailed;
    }

    if (!CommandBarManager_CommandBar_Original &&
        !CommandBarControl_OnApplyTemplate_Original &&
        !CommandBarControl_Wave1_OnApplyTemplate_Original) {
        Wh_Log(L"No command bar symbol was found");
        return SymbolHookResult::NoSymbolFound;
    }

    return SymbolHookResult::Success;
}

// Check if FileExplorerExtensions.dll is already mapped into explorer.exe
static HMODULE GetFileExplorerExtensionsModuleHandle() {
    return GetModuleHandleW(L"FileExplorerExtensions.dll");
}

// Install FileExplorerExtensions.dll symbol hooks atomically once the module
// loads
static bool HookFileExplorerExtensionsIfLoaded(bool applyHooks) {
    if (g_symbolsHooked) {
        return true;
    }
    HMODULE module = GetFileExplorerExtensionsModuleHandle();
    if (!module) {
        return true;
    }
    if (g_symbolsHooked.exchange(true)) {
        return true;
    }

    Wh_Log(L"Hooking FileExplorerExtensions.dll");
    switch (HookFileExplorerExtensionsSymbols(module)) {
        case SymbolHookResult::Success:
            break;
        case SymbolHookResult::ResolutionFailed:
            g_symbolsHooked = false;
            return false;
        case SymbolHookResult::NoSymbolFound:
            return false;
    }

    if (applyHooks) {
        Wh_ApplyHookOperations();
    }
    return true;
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
static LoadLibraryExW_t LoadLibraryExW_Original = nullptr;

// Intercept deferred loading of FileExplorerExtensions.dll when Explorer opens
// a window
static HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                          HANDLE hFile,
                                          DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (!module || g_unloading || !lpLibFileName) {
        return module;
    }

    PCWSTR fileName = lpLibFileName;
    for (PCWSTR p = lpLibFileName; *p; p++) {
        if (*p == L'\\' || *p == L'/') {
            fileName = p + 1;
        }
    }

    if (_wcsicmp(fileName, L"FileExplorerExtensions.dll") == 0 ||
        _wcsicmp(fileName, L"FileExplorerExtensions") == 0) {
        HookFileExplorerExtensionsIfLoaded(true);
    }
    return module;
}

// ============================================================================
// Cross-Thread Window Dispatch & Multi-Window Live Refresh
// ============================================================================

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

// Marshal a synchronous callback onto a target Explorer HWND's owning UI thread
static bool RunFromWindowThread(HWND hWnd,
                                RunFromWindowThreadProc_t proc,
                                PVOID procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RunFromWindowThreadParam {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }
    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    auto* param = reinterpret_cast<RunFromWindowThreadParam*>(
                        cwp->lParam);
                    param->proc(param->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);

    if (!hook) {
        return false;
    }

    RunFromWindowThreadParam param{proc, procParam};
    SendMessageW(hWnd, runFromWindowThreadRegisteredMsg, 0,
                 reinterpret_cast<LPARAM>(&param));
    UnhookWindowsHookEx(hook);
    return true;
}

// Refresh custom buttons and built-in visibility across every open File
// Explorer window
static void RefreshAllExplorerWindows() {
    if (g_unloading) {
        return;
    }
    for (HWND hWnd : GetFileExplorerWnds()) {
        RunFromWindowThread(
            hWnd, [](PVOID) { RefreshButtonsForCurrentThread(); }, nullptr);
    }
}

// ============================================================================
// Hierarchical Tree Builder, Atomic JSON Persistence & Windhawk Settings Bridge
// ============================================================================

// Detached snapshot of all mod configuration fields for thread-safe JSON/GUI
// I/O
struct ConfigSnapshot {
    bool showSettingsButton = true;
    bool placeOnSecondaryBar = true;
    bool disabledInsteadOfHidden = false;
    bool openMenuOnHover = false;
    int menuHoverDelay = 400;
    std::vector<ActionItem> flatItems;
    bool hideDefaultButtons[kDefaultButtonCount] = {};
    bool hideSeparatorAfterButton[kDefaultButtonCount] = {};
    bool hideMoreButton = false;
    std::wstring customLabels[kDefaultButtonCount];
};

// Construct sorted dropdown menu trees from a flat item list in O(N log N)
static std::vector<ActionItem> BuildItemHierarchy(
    std::vector<ActionItem> const& flatItems) {
    std::unordered_map<std::wstring, std::vector<size_t>> childrenByParent;
    std::unordered_set<std::wstring> validMenuIds;

    for (size_t i = 0; i < flatItems.size(); i++) {
        auto const& item = flatItems[i];
        if (item.isMenu || IsShellClsidCommand(item.command)) {
            validMenuIds.insert(ToLower(item.id));
        }
        if (!item.parent.empty()) {
            childrenByParent[ToLower(item.parent)].push_back(i);
        }
    }

    std::vector<ActionItem> rootItems;
    std::vector<bool> attachedItemIndices(flatItems.size(), false);
    for (size_t i = 0; i < flatItems.size(); i++) {
        if (flatItems[i].parent.empty()) {
            ActionItem copy = flatItems[i];
            copy.subItems.clear();
            rootItems.push_back(std::move(copy));
            attachedItemIndices[i] = true;
        }
    }

    std::stable_sort(rootItems.begin(), rootItems.end(),
                     [](const ActionItem& a, const ActionItem& b) {
                         return a.order < b.order;
                     });

    std::unordered_set<std::wstring> activeAncestors;
    std::function<void(ActionItem&, size_t)> attachChildren =
        [&](ActionItem& node, size_t depth) {
            if ((!node.isMenu && !IsShellClsidCommand(node.command)) ||
                depth >= kMaxMenuHierarchyDepth) {
                return;
            }

            std::wstring lowerId = ToLower(node.id);
            auto mapIt = childrenByParent.find(lowerId);
            if (mapIt == childrenByParent.end()) {
                return;
            }

            activeAncestors.insert(lowerId);
            for (size_t childIdx : mapIt->second) {
                const auto& candidate = flatItems[childIdx];
                if ((candidate.isMenu ||
                     IsShellClsidCommand(candidate.command)) &&
                    activeAncestors.contains(ToLower(candidate.id))) {
                    Wh_Log(
                        L"Warning: Skipping cyclic menu reference '%s' -> '%s'",
                        node.id.c_str(), candidate.id.c_str());
                    continue;
                }

                attachedItemIndices[childIdx] = true;
                ActionItem child = candidate;
                child.subItems.clear();
                attachChildren(child, depth + 1);
                node.subItems.push_back(std::move(child));
            }

            std::stable_sort(node.subItems.begin(), node.subItems.end(),
                             [](const ActionItem& a, const ActionItem& b) {
                                 return a.order < b.order;
                             });

            activeAncestors.erase(lowerId);
        };

    for (auto& root : rootItems) {
        attachChildren(root, 0);
    }

    for (size_t i = 0; i < flatItems.size(); i++) {
        if (!flatItems[i].parent.empty() && !attachedItemIndices[i]) {
            const auto& item = flatItems[i];
            if (validMenuIds.find(ToLower(item.parent)) == validMenuIds.end()) {
                Wh_Log(
                    L"Warning: Item '%s' references unknown or non-menu parent "
                    L"ID '%s' - item will not be visible",
                    item.id.c_str(), item.parent.c_str());
            } else {
                Wh_Log(
                    L"Warning: Item '%s' (parent '%s') is unreachable from the "
                    L"root toolbar (disconnected cycle or depth > %zu) - item "
                    L"will not be visible",
                    item.id.c_str(), item.parent.c_str(),
                    kMaxMenuHierarchyDepth);
            }
        }
    }

    return rootItems;
}

// Resolve %LOCALAPPDATA%\DynamicExplorerCommandBar directory path
static std::wstring GetConfigDirectoryPath() {
    PWSTR localAppData = nullptr;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr,
                                       &localAppData)) &&
        localAppData) {
        std::wstring dir =
            std::wstring(localAppData) + L"\\DynamicExplorerCommandBar";
        CoTaskMemFree(localAppData);
        return dir;
    }

    WCHAR envBuf[MAX_PATH * 2];
    DWORD len =
        GetEnvironmentVariableW(L"LOCALAPPDATA", envBuf, ARRAYSIZE(envBuf));
    if (len > 0 && len < ARRAYSIZE(envBuf)) {
        return std::wstring(envBuf) + L"\\DynamicExplorerCommandBar";
    }
    return L"";
}

// Resolve %LOCALAPPDATA%\DynamicExplorerCommandBar\config.json file path
static std::wstring GetConfigFilePath() {
    std::wstring dir = GetConfigDirectoryPath();
    return dir.empty() ? L"" : (dir + L"\\config.json");
}

// Read all settings directly from Windhawk's native settings storage
static ConfigSnapshot ReadWindhawkSettingsSnapshot(
    bool* outUseGuiJson = nullptr) {
    ConfigSnapshot snap;

    auto srcSetting = WindhawkUtils::StringSetting::make(L"configSource");
    bool useGui = (_wcsicmp(srcSetting.get(), L"windhawk") != 0);
    if (outUseGuiJson) {
        *outUseGuiJson = useGui;
    }

    snap.showSettingsButton = Wh_GetIntSetting(L"showSettingsButton") != 0;
    snap.placeOnSecondaryBar = Wh_GetIntSetting(L"placeOnSecondaryBar") != 0;
    snap.disabledInsteadOfHidden =
        Wh_GetIntSetting(L"disabledInsteadOfHidden") != 0;

    for (int i = 0; i < kDefaultButtonCount; i++) {
        snap.hideDefaultButtons[i] =
            Wh_GetIntSetting(L"hideDefaultButtons.%s",
                             kDefaultButtons[i].settingKey) != 0;
    }

    snap.hideMoreButton =
        Wh_GetIntSetting(L"hideDefaultButtons.moreOptions") != 0;

    memset(snap.hideSeparatorAfterButton, 0,
           sizeof(snap.hideSeparatorAfterButton));
    snap.hideSeparatorAfterButton[kNewButtonIndex] =
        Wh_GetIntSetting(L"hideDefaultButtons.separatorAfterNew") != 0;
    snap.hideSeparatorAfterButton[kDeleteButtonIndex] =
        Wh_GetIntSetting(L"hideDefaultButtons.separatorAfterDelete") != 0;
    snap.hideSeparatorAfterButton[kViewButtonIndex] =
        Wh_GetIntSetting(L"hideDefaultButtons.separatorAfterView") != 0;

    for (int i = 0; i < kDefaultButtonCount; i++) {
        auto labelSetting = WindhawkUtils::StringSetting::make(
            L"systemButtonLabels.%s", kDefaultButtons[i].settingKey);
        snap.customLabels[i] = TrimWhitespaceAndQuotes(labelSetting.get());
    }

    snap.openMenuOnHover = Wh_GetIntSetting(L"menuHover.openOnHover") != 0;
    int menuHoverDelay = Wh_GetIntSetting(L"menuHover.delay");
    snap.menuHoverDelay = menuHoverDelay >= 0 ? menuHoverDelay : 0;

    for (size_t i = 0; i < kMaxConfigItems; i++) {
        WCHAR prefix[64];
        swprintf(prefix, ARRAYSIZE(prefix), L"items[%zu]", i);

        auto idSetting = WindhawkUtils::StringSetting::make(L"%s.id", prefix);
        auto cmdSetting =
            WindhawkUtils::StringSetting::make(L"%s.command", prefix);
        auto labelSetting =
            WindhawkUtils::StringSetting::make(L"%s.labelText", prefix);

        if (!*idSetting.get() && !*cmdSetting.get() && !*labelSetting.get()) {
            break;
        }

        ActionItem item;
        item.id = TrimWhitespaceAndQuotes(idSetting.get());
        if (item.id.empty()) {
            item.id = L"item_" + std::to_wstring(i);
        }

        auto typeStr = WindhawkUtils::StringSetting::make(L"%s.type", prefix);
        item.isMenu = (wcscmp(typeStr.get(), L"menu") == 0);

        item.parent = TrimWhitespaceAndQuotes(
            WindhawkUtils::StringSetting::make(L"%s.parent", prefix).get());
        item.labelText = labelSetting.get();
        item.command = TrimWhitespace(cmdSetting.get());
        item.parameters =
            WindhawkUtils::StringSetting::make(L"%s.parameters", prefix).get();
        item.matchExtensions =
            WindhawkUtils::StringSetting::make(L"%s.matchExtensions", prefix)
                .get();
        item.icon =
            WindhawkUtils::StringSetting::make(L"%s.iconGlyph", prefix).get();

        auto orderSetting =
            WindhawkUtils::StringSetting::make(L"%s.order", prefix);
        double parsedOrder =
            (*orderSetting.get()) ? _wtof(orderSetting.get()) : 0.0;
        item.order = std::isfinite(parsedOrder) ? parsedOrder : 0.0;

        item.hideIcon = Wh_GetIntSetting(L"%s.hideIcon", prefix) != 0;
        item.showLabel = Wh_GetIntSetting(L"%s.showLabel", prefix) != 0;
        item.separatorBefore =
            Wh_GetIntSetting(L"%s.separatorBefore", prefix) != 0;
        item.separatorAfter =
            Wh_GetIntSetting(L"%s.separatorAfter", prefix) != 0;

        snap.flatItems.push_back(std::move(item));
    }

    return snap;
}

// Convert a ConfigSnapshot into a JsonValue document (optionally including UI
// metadata)
static JsonValue SerializeConfigToJson(ConfigSnapshot const& cfg,
                                       bool includeMeta = false,
                                       bool loadedFromJson = false,
                                       bool useGuiJson = true) {
    JsonValue root = JsonValue::MakeObject();
    root.Set(L"schemaVersion", JsonValue::MakeNumber(1));
    root.Set(L"showSettingsButton",
             JsonValue::MakeBool(cfg.showSettingsButton));
    root.Set(L"placeOnSecondaryBar",
             JsonValue::MakeBool(cfg.placeOnSecondaryBar));
    root.Set(L"disabledInsteadOfHidden",
             JsonValue::MakeBool(cfg.disabledInsteadOfHidden));

    JsonValue menuHover = JsonValue::MakeObject();
    menuHover.Set(L"openOnHover", JsonValue::MakeBool(cfg.openMenuOnHover));
    menuHover.Set(L"delay", JsonValue::MakeNumber(cfg.menuHoverDelay));
    root.Set(L"menuHover", std::move(menuHover));

    JsonValue hideObj = JsonValue::MakeObject();
    for (int i = 0; i < kDefaultButtonCount; i++) {
        hideObj.Set(kDefaultButtons[i].settingKey,
                    JsonValue::MakeBool(cfg.hideDefaultButtons[i]));
    }
    hideObj.Set(
        L"separatorAfterNew",
        JsonValue::MakeBool(cfg.hideSeparatorAfterButton[kNewButtonIndex]));
    hideObj.Set(
        L"separatorAfterDelete",
        JsonValue::MakeBool(cfg.hideSeparatorAfterButton[kDeleteButtonIndex]));
    hideObj.Set(
        L"separatorAfterView",
        JsonValue::MakeBool(cfg.hideSeparatorAfterButton[kViewButtonIndex]));
    hideObj.Set(L"moreOptions", JsonValue::MakeBool(cfg.hideMoreButton));
    root.Set(L"hideDefaultButtons", std::move(hideObj));

    JsonValue labelsObj = JsonValue::MakeObject();
    for (int i = 0; i < kDefaultButtonCount; i++) {
        labelsObj.Set(kDefaultButtons[i].settingKey,
                      JsonValue::MakeString(cfg.customLabels[i]));
    }
    root.Set(L"systemButtonLabels", std::move(labelsObj));

    JsonValue itemsArr = JsonValue::MakeArray();
    itemsArr.arrVal.reserve(cfg.flatItems.size());
    for (auto const& item : cfg.flatItems) {
        JsonValue obj = JsonValue::MakeObject();
        obj.Set(L"type",
                JsonValue::MakeString(item.isMenu ? L"menu" : L"button"));
        obj.Set(L"id", JsonValue::MakeString(item.id));
        obj.Set(L"parent", JsonValue::MakeString(item.parent));
        obj.Set(L"order", JsonValue::MakeNumber(item.order));
        obj.Set(L"command", JsonValue::MakeString(item.command));
        obj.Set(L"parameters", JsonValue::MakeString(item.parameters));
        obj.Set(L"matchExtensions",
                JsonValue::MakeString(item.matchExtensions));
        obj.Set(L"iconGlyph", JsonValue::MakeString(item.icon));
        obj.Set(L"hideIcon", JsonValue::MakeBool(item.hideIcon));
        obj.Set(L"showLabel", JsonValue::MakeBool(item.showLabel));
        obj.Set(L"labelText", JsonValue::MakeString(item.labelText));
        obj.Set(L"separatorBefore", JsonValue::MakeBool(item.separatorBefore));
        obj.Set(L"separatorAfter", JsonValue::MakeBool(item.separatorAfter));
        itemsArr.arrVal.push_back(std::move(obj));
    }
    root.Set(L"items", std::move(itemsArr));

    if (includeMeta) {
        JsonValue meta = JsonValue::MakeObject();
        meta.Set(L"configPath", JsonValue::MakeString(GetConfigFilePath()));
        meta.Set(L"loadedFromJson", JsonValue::MakeBool(loadedFromJson));
        meta.Set(L"useGuiJson", JsonValue::MakeBool(useGuiJson));
        meta.Set(L"isDarkTheme", JsonValue::MakeBool(IsDarkThemeActive()));
        meta.Set(L"modVersion", JsonValue::MakeString(L"1.2.0"));
        root.Set(L"_meta", std::move(meta));
    }

    return root;
}

// Parse a JsonValue config document into a ConfigSnapshot (clamps/defaults on
// disk loads; keeps raw values when normalizeDefaults is false for API checks)
static bool TryParseConfigFromJson(JsonValue const& root,
                                   ConfigSnapshot& outCfg,
                                   bool normalizeDefaults = true) {
    if (root.type != JsonValue::Type::Object) {
        return false;
    }

    ConfigSnapshot parsed;
    parsed.showSettingsButton = root.GetBool(L"showSettingsButton", true);
    parsed.placeOnSecondaryBar = root.GetBool(L"placeOnSecondaryBar", true);
    parsed.disabledInsteadOfHidden =
        root.GetBool(L"disabledInsteadOfHidden", false);

    if (auto const* mh = root.Find(L"menuHover");
        mh && mh->type == JsonValue::Type::Object) {
        parsed.openMenuOnHover = mh->GetBool(L"openOnHover", false);
        int delay = static_cast<int>(mh->GetNumber(L"delay", 400.0));
        parsed.menuHoverDelay =
            normalizeDefaults ? std::clamp(delay, 0, 5000) : delay;
    }

    if (auto const* hideObj = root.Find(L"hideDefaultButtons");
        hideObj && hideObj->type == JsonValue::Type::Object) {
        for (int i = 0; i < kDefaultButtonCount; i++) {
            parsed.hideDefaultButtons[i] =
                hideObj->GetBool(kDefaultButtons[i].settingKey, false);
        }
        parsed.hideSeparatorAfterButton[kNewButtonIndex] =
            hideObj->GetBool(L"separatorAfterNew", false);
        parsed.hideSeparatorAfterButton[kDeleteButtonIndex] =
            hideObj->GetBool(L"separatorAfterDelete", false);
        parsed.hideSeparatorAfterButton[kViewButtonIndex] =
            hideObj->GetBool(L"separatorAfterView", false);
        parsed.hideMoreButton = hideObj->GetBool(L"moreOptions", false);
    }

    if (auto const* lblObj = root.Find(L"systemButtonLabels");
        lblObj && lblObj->type == JsonValue::Type::Object) {
        for (int i = 0; i < kDefaultButtonCount; i++) {
            parsed.customLabels[i] = TrimWhitespaceAndQuotes(
                lblObj->GetString(kDefaultButtons[i].settingKey, L""));
        }
    }

    if (auto const* itemsVal = root.Find(L"items")) {
        if (itemsVal->type != JsonValue::Type::Array) {
            return false;
        }
        size_t limit = std::min(itemsVal->arrVal.size(), kMaxConfigItems);
        parsed.flatItems.reserve(limit);

        for (size_t i = 0; i < limit; i++) {
            auto const& elem = itemsVal->arrVal[i];
            if (elem.type != JsonValue::Type::Object) {
                continue;
            }

            ActionItem item;
            std::wstring typeStr = ToLower(elem.GetString(L"type", L"button"));
            item.isMenu = (typeStr == L"menu");
            item.id = TrimWhitespaceAndQuotes(elem.GetString(L"id", L""));
            if (normalizeDefaults && item.id.empty()) {
                item.id = L"item_" + std::to_wstring(i);
            }
            item.parent =
                TrimWhitespaceAndQuotes(elem.GetString(L"parent", L""));
            double ord = elem.GetNumber(L"order", 0.0);
            item.order = std::isfinite(ord) ? ord : 0.0;
            item.command = TrimWhitespace(elem.GetString(L"command", L""));
            item.parameters = elem.GetString(L"parameters", L"");
            item.matchExtensions = elem.GetString(L"matchExtensions", L"");
            item.icon = elem.GetString(L"iconGlyph", L"");
            item.hideIcon = elem.GetBool(L"hideIcon", false);
            item.showLabel = elem.GetBool(L"showLabel", false);
            item.labelText = elem.GetString(L"labelText", L"");
            item.separatorBefore = elem.GetBool(L"separatorBefore", false);
            item.separatorAfter = elem.GetBool(L"separatorAfter", false);

            parsed.flatItems.push_back(std::move(item));
        }
    }

    outCfg = std::move(parsed);
    return true;
}

// Atomically save a ConfigSnapshot to
// %LOCALAPPDATA%\DynamicExplorerCommandBar\config.json
static bool SaveConfigSnapshotAtomic(ConfigSnapshot const& cfg) {
    std::wstring dir = GetConfigDirectoryPath();
    std::wstring path = GetConfigFilePath();
    if (dir.empty() || path.empty()) {
        return false;
    }

    int dirRes = SHCreateDirectoryExW(nullptr, dir.c_str(), nullptr);
    if (dirRes != ERROR_SUCCESS && dirRes != ERROR_ALREADY_EXISTS &&
        dirRes != ERROR_FILE_EXISTS) {
        Wh_Log(L"SHCreateDirectoryExW failed for %s: %d", dir.c_str(), dirRes);
        return false;
    }

    JsonValue doc = SerializeConfigToJson(cfg, false);
    std::string utf8 = WideToUtf8(SerializeJson(doc, true));
    utf8.push_back('\n');

    std::wstring tmpPath = path + L".tmp";
    HANDLE hFile = CreateFileW(tmpPath.c_str(), GENERIC_WRITE, 0, nullptr,
                               CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        Wh_Log(L"CreateFileW failed for %s: %u", tmpPath.c_str(),
               GetLastError());
        return false;
    }

    bool writeOk = true;
    size_t totalWritten = 0;
    while (totalWritten < utf8.size()) {
        DWORD chunk = 0;
        if (!WriteFile(hFile, utf8.data() + totalWritten,
                       static_cast<DWORD>(utf8.size() - totalWritten), &chunk,
                       nullptr) ||
            chunk == 0) {
            writeOk = false;
            break;
        }
        totalWritten += chunk;
    }

    if (writeOk) {
        FlushFileBuffers(hFile);
    }
    CloseHandle(hFile);

    if (!writeOk) {
        DeleteFileW(tmpPath.c_str());
        return false;
    }

    if (!MoveFileExW(tmpPath.c_str(), path.c_str(),
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        Wh_Log(L"MoveFileExW failed for %s: %u", path.c_str(), GetLastError());
        DeleteFileW(tmpPath.c_str());
        return false;
    }

    return true;
}

// Read and parse %LOCALAPPDATA%\DynamicExplorerCommandBar\config.json if
// present
static bool LoadConfigSnapshotFromFile(ConfigSnapshot& outCfg) {
    std::wstring path = GetConfigFilePath();
    if (path.empty() || !PathFileExistsW(path.c_str())) {
        return false;
    }

    std::vector<uint8_t> rawBytes;
    if (!TryReadFileBytesLimited(path, 4 * 1024 * 1024, rawBytes)) {
        return false;
    }

    std::wstring wideJson = Utf8ToWide(std::string_view(
        reinterpret_cast<const char*>(rawBytes.data()), rawBytes.size()));
    JsonValue parsed;
    if (!ParseJson(wideJson, &parsed)) {
        Wh_Log(
            L"Failed to parse config.json - falling back to Windhawk settings");
        return false;
    }

    return TryParseConfigFromJson(parsed, outCfg);
}

// Apply a validated ConfigSnapshot to global settings and rebuild the sorted
// toolbar tree
static void ApplyConfigSnapshotToGlobal(ConfigSnapshot snap,
                                        bool useGuiJson,
                                        bool loadedFromJson) {
    ClearIconCache();
    std::vector<ActionItem> tree = BuildItemHierarchy(snap.flatItems);

    std::lock_guard<std::mutex> lock(g_settings.mutex);
    g_settings.useGuiJson = useGuiJson;
    g_settings.loadedFromJson = loadedFromJson;
    g_settings.showSettingsButton = snap.showSettingsButton;
    g_settings.placeOnSecondaryBar = snap.placeOnSecondaryBar;
    g_settings.disabledInsteadOfHidden = snap.disabledInsteadOfHidden;
    g_settings.openMenuOnHover = snap.openMenuOnHover;
    g_settings.menuHoverDelay = snap.menuHoverDelay;
    memcpy(g_settings.hideDefaultButtons, snap.hideDefaultButtons,
           sizeof(g_settings.hideDefaultButtons));
    memcpy(g_settings.hideSeparatorAfterButton, snap.hideSeparatorAfterButton,
           sizeof(g_settings.hideSeparatorAfterButton));
    g_settings.hideMoreButton = snap.hideMoreButton;
    for (int i = 0; i < kDefaultButtonCount; i++) {
        g_settings.customLabels[i] = std::move(snap.customLabels[i]);
    }
    g_settings.flatItems = std::move(snap.flatItems);
    g_settings.items = std::move(tree);
}

// Capture a thread-safe copy of the active configuration for the Settings GUI
// API
static ConfigSnapshot CaptureCurrentConfigSnapshot(
    bool* outLoadedFromJson = nullptr,
    bool* outUseGuiJson = nullptr) {
    ConfigSnapshot snap;
    std::lock_guard<std::mutex> lock(g_settings.mutex);
    if (outLoadedFromJson) {
        *outLoadedFromJson = g_settings.loadedFromJson;
    }
    if (outUseGuiJson) {
        *outUseGuiJson = g_settings.useGuiJson;
    }
    snap.showSettingsButton = g_settings.showSettingsButton;
    snap.placeOnSecondaryBar = g_settings.placeOnSecondaryBar;
    snap.disabledInsteadOfHidden = g_settings.disabledInsteadOfHidden;
    snap.openMenuOnHover = g_settings.openMenuOnHover;
    snap.menuHoverDelay = g_settings.menuHoverDelay;
    memcpy(snap.hideDefaultButtons, g_settings.hideDefaultButtons,
           sizeof(snap.hideDefaultButtons));
    memcpy(snap.hideSeparatorAfterButton, g_settings.hideSeparatorAfterButton,
           sizeof(snap.hideSeparatorAfterButton));
    snap.hideMoreButton = g_settings.hideMoreButton;
    for (int i = 0; i < kDefaultButtonCount; i++) {
        snap.customLabels[i] = g_settings.customLabels[i];
    }
    snap.flatItems = g_settings.flatItems;
    return snap;
}

// Load active settings from GUI JSON (when enabled & present) or Windhawk
// fallback
static void LoadSettings() {
    bool useGuiJson = true;
    ConfigSnapshot windhawkSnap = ReadWindhawkSettingsSnapshot(&useGuiJson);

    if (useGuiJson) {
        ConfigSnapshot jsonSnap;
        if (LoadConfigSnapshotFromFile(jsonSnap)) {
            ApplyConfigSnapshotToGlobal(std::move(jsonSnap), true, true);
            return;
        }
    }

    ApplyConfigSnapshotToGlobal(std::move(windhawkSnap), useGuiJson, false);
}

// ============================================================================
// Registry Shell Extension Scanner (IContextMenu & IExplorerCommand)
// ============================================================================

// Read a REG_SZ / REG_EXPAND_SZ registry value into a std::wstring
static std::wstring ReadRegStringValue(HKEY hRoot,
                                       PCWSTR subKey,
                                       PCWSTR valueName = nullptr) {
    WCHAR buf[512];
    DWORD size = sizeof(buf);
    if (RegGetValueW(hRoot, subKey, valueName,
                     RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ | RRF_NOEXPAND,
                     nullptr, buf, &size) == ERROR_SUCCESS &&
        buf[0]) {
        return ExpandEnvVars(buf);
    }
    return L"";
}

// Check if a string is a valid braced GUID and normalize it to uppercase
// `{...}`
static bool TryNormalizeClsidString(std::wstring_view raw,
                                    std::wstring& outNormalized) {
    std::wstring s = TrimWhitespaceAndQuotes(std::wstring(raw));
    if (s.empty()) {
        return false;
    }
    if (s.front() != L'{') {
        s.insert(s.begin(), L'{');
    }
    if (s.back() != L'}') {
        s.push_back(L'}');
    }
    CLSID clsid{};
    if (FAILED(CLSIDFromString(s.c_str(), &clsid))) {
        return false;
    }
    WCHAR formatted[64]{};
    if (StringFromGUID2(clsid, formatted, ARRAYSIZE(formatted)) <= 0) {
        return false;
    }
    outNormalized = formatted;
    return true;
}

// Scan HKCR for installed classic IContextMenu and modern IExplorerCommand
// shell handlers
static JsonValue ScanInstalledShellExtensionsJson() {
    struct DiscoveredExt {
        std::wstring clsid;
        std::wstring name;
        std::wstring kind;
        std::wstring modulePath;
        bool scopeFiles = false;
        bool scopeFolders = false;
        bool scopeBackground = false;
    };

    std::unordered_map<std::wstring, DiscoveredExt> byClsid;

    auto registerCandidate = [&](std::wstring const& rawClsid,
                                 std::wstring const& candidateName,
                                 std::wstring const& kind, int scopeFlag) {
        std::wstring normClsid;
        if (!TryNormalizeClsidString(rawClsid, normClsid)) {
            return;
        }
        std::wstring keyLower = ToLower(normClsid);

        std::wstring clsidKey = L"CLSID\\" + normClsid;
        std::wstring inproc = ReadRegStringValue(
            HKEY_CLASSES_ROOT, (clsidKey + L"\\InprocServer32").c_str());
        if (inproc.empty()) {
            inproc = ReadRegStringValue(
                HKEY_CLASSES_ROOT, (clsidKey + L"\\LocalServer32").c_str());
        }

        // Skip orphaned CLSIDs with no registered COM server binary
        if (inproc.empty()) {
            return;
        }

        auto& entry = byClsid[keyLower];
        if (entry.clsid.empty()) {
            entry.clsid = normClsid;
            entry.kind = kind;
            entry.modulePath = inproc;

            std::wstring friendly = candidateName;
            if (friendly.empty() || friendly.front() == L'{') {
                std::wstring regName =
                    ReadRegStringValue(HKEY_CLASSES_ROOT, clsidKey.c_str());
                if (!regName.empty() && regName.front() != L'{') {
                    friendly = regName;
                }
            }
            if (friendly.empty() || friendly.front() == L'{') {
                PCWSTR modFile = PathFindFileNameW(inproc.c_str());
                friendly = (modFile && *modFile) ? modFile : normClsid;
            }
            entry.name = friendly;
        }

        if (scopeFlag == 1) {
            entry.scopeFiles = true;
        } else if (scopeFlag == 2) {
            entry.scopeFolders = true;
        } else if (scopeFlag == 3) {
            entry.scopeBackground = true;
        } else if (scopeFlag == 4) {
            entry.scopeFiles = true;
            entry.scopeFolders = true;
        }
    };

    struct ContextScanRoot {
        PCWSTR subKey;
        int scopeFlag;
    };
    static constexpr ContextScanRoot kContextRoots[] = {
        {L"*\\shellex\\ContextMenuHandlers", 1},
        {L"Directory\\shellex\\ContextMenuHandlers", 2},
        {L"Directory\\Background\\shellex\\ContextMenuHandlers", 3},
        {L"Folder\\shellex\\ContextMenuHandlers", 2},
        {L"AllFilesystemObjects\\shellex\\ContextMenuHandlers", 4},
    };

    for (auto const& root : kContextRoots) {
        HKEY hKey = nullptr;
        if (RegOpenKeyExW(HKEY_CLASSES_ROOT, root.subKey, 0, KEY_READ, &hKey) !=
            ERROR_SUCCESS) {
            continue;
        }
        for (DWORD idx = 0;; idx++) {
            WCHAR subName[256];
            DWORD subLen = ARRAYSIZE(subName);
            if (RegEnumKeyExW(hKey, idx, subName, &subLen, nullptr, nullptr,
                              nullptr, nullptr) != ERROR_SUCCESS) {
                break;
            }
            std::wstring fullSub = std::wstring(root.subKey) + L"\\" + subName;
            std::wstring clsidVal =
                ReadRegStringValue(HKEY_CLASSES_ROOT, fullSub.c_str());
            if (clsidVal.empty() && subName[0] == L'{') {
                clsidVal = subName;
            }
            registerCandidate(clsidVal, subName, L"IContextMenu",
                              root.scopeFlag);
        }
        RegCloseKey(hKey);
    }

    static constexpr ContextScanRoot kVerbRoots[] = {
        {L"*\\shell", 1},
        {L"Directory\\shell", 2},
        {L"Directory\\Background\\shell", 3},
    };

    for (auto const& root : kVerbRoots) {
        HKEY hKey = nullptr;
        if (RegOpenKeyExW(HKEY_CLASSES_ROOT, root.subKey, 0, KEY_READ, &hKey) !=
            ERROR_SUCCESS) {
            continue;
        }
        for (DWORD idx = 0;; idx++) {
            WCHAR subName[256];
            DWORD subLen = ARRAYSIZE(subName);
            if (RegEnumKeyExW(hKey, idx, subName, &subLen, nullptr, nullptr,
                              nullptr, nullptr) != ERROR_SUCCESS) {
                break;
            }
            std::wstring fullSub = std::wstring(root.subKey) + L"\\" + subName;
            std::wstring handlerClsid = ReadRegStringValue(
                HKEY_CLASSES_ROOT, fullSub.c_str(), L"ExplorerCommandHandler");
            if (!handlerClsid.empty()) {
                std::wstring title = ReadRegStringValue(
                    HKEY_CLASSES_ROOT, fullSub.c_str(), L"MUIVerb");
                if (title.empty() || title.front() == L'@') {
                    title = subName;
                }
                registerCandidate(handlerClsid, title, L"IExplorerCommand",
                                  root.scopeFlag);
            }
        }
        RegCloseKey(hKey);
    }

    std::vector<DiscoveredExt> sorted;
    sorted.reserve(byClsid.size());
    for (auto& kv : byClsid) {
        sorted.push_back(std::move(kv.second));
    }

    std::sort(sorted.begin(), sorted.end(),
              [](DiscoveredExt const& a, DiscoveredExt const& b) {
                  return _wcsicmp(a.name.c_str(), b.name.c_str()) < 0;
              });

    JsonValue arr = JsonValue::MakeArray();
    arr.arrVal.reserve(sorted.size());
    for (auto const& ext : sorted) {
        JsonValue item = JsonValue::MakeObject();
        item.Set(L"name", JsonValue::MakeString(ext.name));
        item.Set(L"clsid", JsonValue::MakeString(ext.clsid));
        item.Set(L"command",
                 JsonValue::MakeString(L"shell:clsid:" + ext.clsid));
        item.Set(L"kind", JsonValue::MakeString(ext.kind));
        item.Set(L"module", JsonValue::MakeString(ext.modulePath));

        std::wstring scopes;
        if (ext.scopeFiles) {
            scopes += L"Files";
        }
        if (ext.scopeFolders) {
            if (!scopes.empty()) {
                scopes += L", ";
            }
            scopes += L"Folders";
        }
        if (ext.scopeBackground) {
            if (!scopes.empty()) {
                scopes += L", ";
            }
            scopes += L"Background";
        }
        item.Set(L"scopes", JsonValue::MakeString(scopes));
        arr.arrVal.push_back(std::move(item));
    }

    JsonValue res = JsonValue::MakeObject();
    res.Set(L"extensions", std::move(arr));
    return res;
}

// ============================================================================
// On-Demand Ephemeral Loopback Settings GUI Server (127.0.0.1:0)
// ============================================================================

// Embedded offline Fluent Settings GUI HTML/CSS/JS payload (defined below)
static std::string_view GetSettingsGuiHtml();

// RAII wrapper for Winsock initialization scoped strictly to the on-demand
// server thread
struct WsaScope {
    bool initialized = false;
    WsaScope() {
        WSADATA wsa{};
        initialized = (WSAStartup(MAKEWORD(2, 2), &wsa) == 0);
    }
    ~WsaScope() {
        if (initialized) {
            WSACleanup();
        }
    }
};

// Synchronized state for the temporary localhost Settings GUI HTTP server
struct SettingsServerState {
    std::mutex mutex;
    std::condition_variable readyCv;
    HANDLE thread = nullptr;
    SOCKET listenSocket = INVALID_SOCKET;
    uint16_t port = 0;
    std::string token;
    bool running = false;
    bool ready = false;
    bool stopRequested = false;
    bool clientConnected = false;
    ULONGLONG lastActivityTick = 0;
    ULONGLONG shutdownDeadlineTick = 0;
    std::atomic<bool> browseDialogOpen{false};
};

static SettingsServerState g_settingsServer;

// Generate a cryptographically random 256-bit hex session token using
// CoCreateGuid
static std::string GenerateSessionToken() {
    std::string out;
    out.reserve(64);
    static constexpr char kHex[] = "0123456789abcdef";
    for (int g = 0; g < 2; g++) {
        GUID guid{};
        if (FAILED(CoCreateGuid(&guid))) {
            ULONGLONG fallback =
                GetTickCount64() ^ static_cast<ULONGLONG>(GetCurrentThreadId());
            memcpy(&guid, &fallback, sizeof(fallback));
        }
        const auto* bytes = reinterpret_cast<const uint8_t*>(&guid);
        for (size_t i = 0; i < sizeof(GUID); i++) {
            out.push_back(kHex[(bytes[i] >> 4) & 0xF]);
            out.push_back(kHex[bytes[i] & 0xF]);
        }
    }
    return out;
}

// Decode a percent-encoded URL query component (`%XX` and `+`) into UTF-8
static std::string UrlDecode(std::string_view input) {
    auto hexVal = [](char c) -> int {
        if (c >= '0' && c <= '9') {
            return c - '0';
        }
        if (c >= 'a' && c <= 'f') {
            return 10 + c - 'a';
        }
        if (c >= 'A' && c <= 'F') {
            return 10 + c - 'A';
        }
        return -1;
    };

    std::string out;
    out.reserve(input.size());
    for (size_t i = 0; i < input.size(); i++) {
        if (input[i] == '%' && i + 2 < input.size()) {
            int hi = hexVal(input[i + 1]);
            int lo = hexVal(input[i + 2]);
            if (hi >= 0 && lo >= 0) {
                out.push_back(static_cast<char>((hi << 4) | lo));
                i += 2;
                continue;
            }
        } else if (input[i] == '+') {
            out.push_back(' ');
            continue;
        }
        out.push_back(input[i]);
    }
    return out;
}

// Extract a URL-decoded query parameter from an HTTP query string
static std::string GetQueryParam(std::string_view query, std::string_view key) {
    size_t pos = 0;
    while (pos < query.size()) {
        size_t amp = query.find('&', pos);
        if (amp == std::string_view::npos) {
            amp = query.size();
        }
        std::string_view pair = query.substr(pos, amp - pos);
        size_t eq = pair.find('=');
        if (eq != std::string_view::npos && pair.substr(0, eq) == key) {
            return UrlDecode(pair.substr(eq + 1));
        }
        pos = amp + 1;
    }
    return {};
}

// Open a native Windows 11 IFileOpenDialog for choosing executables or icon
// files
static bool OpenNativeFilePicker(std::wstring const& mode,
                                 std::wstring& outPath) {
    static constexpr CLSID kCLSID_FileOpenDialog = {
        0xDC1C5A9C,
        0xE88A,
        0x4dde,
        {0xA5, 0xA1, 0x60, 0xF8, 0x2A, 0x20, 0xAE, 0xF7}};

    winrt::com_ptr<IFileOpenDialog> dialog;
    if (FAILED(CoCreateInstance(kCLSID_FileOpenDialog, nullptr,
                                CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(dialog.put()))) ||
        !dialog) {
        return false;
    }

    DWORD opts = 0;
    if (SUCCEEDED(dialog->GetOptions(&opts))) {
        dialog->SetOptions(opts | FOS_FILEMUSTEXIST | FOS_NOCHANGEDIR |
                           FOS_FORCEFILESYSTEM);
    }

    if (mode == L"icon") {
        static constexpr COMDLG_FILTERSPEC kIconFilters[] = {
            {L"Icon & Image Files",
             L"*.ico;*.png;*.svg;*.exe;*.dll;*.bmp;*.jpg;*.jpeg"},
            {L"All Files", L"*.*"},
        };
        dialog->SetTitle(L"Select Icon or Executable");
        dialog->SetFileTypes(ARRAYSIZE(kIconFilters), kIconFilters);
    } else {
        static constexpr COMDLG_FILTERSPEC kCmdFilters[] = {
            {L"Programs & Scripts",
             L"*.exe;*.bat;*.cmd;*.ps1;*.ahk;*.vbs;*.com;*.lnk"},
            {L"All Files", L"*.*"},
        };
        dialog->SetTitle(L"Select Command Executable or Script");
        dialog->SetFileTypes(ARRAYSIZE(kCmdFilters), kCmdFilters);
    }

    HWND owner = GetForegroundWindow();
    if (FAILED(dialog->Show(owner))) {
        return false;
    }

    winrt::com_ptr<IShellItem> item;
    if (FAILED(dialog->GetResult(item.put())) || !item) {
        return false;
    }

    PWSTR filePath = nullptr;
    if (FAILED(item->GetDisplayName(SIGDN_FILESYSPATH, &filePath)) ||
        !filePath) {
        return false;
    }
    outPath = filePath;
    CoTaskMemFree(filePath);
    return true;
}

// Send an entire byte buffer over a connected loopback socket
static void SendAllBytes(SOCKET sock, const char* data, size_t len) {
    size_t sent = 0;
    while (sent < len) {
        int n = send(sock, data + sent, static_cast<int>(len - sent), 0);
        if (n <= 0) {
            break;
        }
        sent += static_cast<size_t>(n);
    }
}

// Format and transmit a complete HTTP/1.1 response over the loopback connection
static void SendHttpResponse(SOCKET sock,
                             int statusCode,
                             const char* statusText,
                             const char* contentType,
                             const char* body,
                             size_t bodyLen,
                             const char* extraHeaders = "") {
    char headerBuf[1024];
    int headerLen = snprintf(headerBuf, sizeof(headerBuf),
                             "HTTP/1.1 %d %s\r\n"
                             "Content-Type: %s\r\n"
                             "Content-Length: %zu\r\n"
                             "X-Content-Type-Options: nosniff\r\n"
                             "Cache-Control: no-store\r\n"
                             "%s"
                             "Connection: close\r\n\r\n",
                             statusCode, statusText, contentType, bodyLen,
                             extraHeaders ? extraHeaders : "");
    if (headerLen > 0) {
        SendAllBytes(sock, headerBuf, static_cast<size_t>(headerLen));
    }
    if (body && bodyLen > 0) {
        SendAllBytes(sock, body, bodyLen);
    }
}

// Convenience wrapper sending a UTF-8 JSON HTTP response
static void SendJsonResponse(SOCKET sock,
                             int statusCode,
                             const char* statusText,
                             JsonValue const& val) {
    std::string utf8 = WideToUtf8(SerializeJson(val, false));
    SendHttpResponse(sock, statusCode, statusText,
                     "application/json; charset=utf-8", utf8.data(),
                     utf8.size());
}

// Extract and cache the native 64x64 File Explorer icon for the Settings app
// titlebar & taskbar
static std::vector<uint8_t> const& GetSettingsAppIconPng() {
    static const std::vector<uint8_t> kIconPng = []() {
        std::vector<uint8_t> png;
        WCHAR exePath[MAX_PATH]{};
        if (GetModuleFileNameW(nullptr, exePath, ARRAYSIZE(exePath)) == 0) {
            wcscpy_s(exePath, ARRAYSIZE(exePath), L"explorer.exe");
        }

        HICON hIcon = nullptr;
        using PrivateExtractIconsW_t =
            UINT(WINAPI*)(LPCWSTR, int, int, int, HICON*, UINT*, UINT, UINT);
        if (HMODULE hUser32 = GetModuleHandleW(L"user32.dll")) {
            if (auto pExtract = reinterpret_cast<PrivateExtractIconsW_t>(
                    GetProcAddress(hUser32, "PrivateExtractIconsW"))) {
                UINT iconId = 0;
                pExtract(exePath, 0, 64, 64, &hIcon, &iconId, 1,
                         LR_DEFAULTCOLOR);
            }
        }
        if (!hIcon) {
            ExtractIconExW(exePath, 0, &hIcon, nullptr, 1);
        }

        if (hIcon) {
            DecodedIcon decoded;
            if (DecodeIcon(hIcon, &decoded)) {
                EncodeDecodedIconToPng(decoded, png);
            }
            DestroyIcon(hIcon);
        }
        return png;
    }();
    return kIconPng;
}

// Validate a ConfigSnapshot before writing config.json to catch malformed
// settings
static bool ValidateConfigSnapshot(ConfigSnapshot const& cfg,
                                   std::wstring& outError) {
    if (cfg.menuHoverDelay < 0 || cfg.menuHoverDelay > 5000) {
        outError = L"Hover delay must be between 0 and 5000 ms.";
        return false;
    }

    std::unordered_map<std::wstring, size_t> idToIndex;
    for (size_t i = 0; i < cfg.flatItems.size(); i++) {
        auto const& item = cfg.flatItems[i];
        if (item.id.empty()) {
            outError =
                L"Item #" + std::to_wstring(i + 1) + L" has an empty Item ID.";
            return false;
        }
        std::wstring lowerId = ToLower(item.id);
        if (!idToIndex.emplace(lowerId, i).second) {
            outError = L"Duplicate Item ID: '" + item.id + L"'.";
            return false;
        }
        if (!std::isfinite(item.order)) {
            outError = L"Item '" + item.id + L"' has an invalid Order value.";
            return false;
        }

        if (IsInternalCommand(item.command)) {
            bool known = IsCommandMatch(item.command, L"Settings") ||
                         IsCommandMatch(item.command, L"OpenWith") ||
                         IsCommandMatch(item.command, L"FolderOptions") ||
                         IsCommandMatch(item.command, L"TogglePreview") ||
                         IsCommandMatch(item.command, L"ToggleDetails");
            if (!known) {
                outError = L"Item '" + item.id +
                           L"' uses an unknown internal command: '" +
                           item.command + L"'.";
                return false;
            }
        }

        std::wstring lowerCmd = ToLower(TrimWhitespaceAndQuotes(item.command));
        if ((lowerCmd.starts_with(L"shell:clsid:") ||
             lowerCmd.starts_with(L"clsid:")) &&
            !TryExtractShellClsid(item.command, nullptr)) {
            outError =
                L"Item '" + item.id + L"' has an invalid shell CLSID GUID.";
            return false;
        }

        int depth = 0;
        for (WCHAR c : item.matchExtensions) {
            if (c == L'(') {
                depth++;
            } else if (c == L')') {
                depth--;
                if (depth < 0) {
                    outError = L"Item '" + item.id +
                               L"' has unbalanced parentheses in its filter.";
                    return false;
                }
            }
        }
        if (depth != 0) {
            outError = L"Item '" + item.id +
                       L"' has an unclosed '(' in its extension filter.";
            return false;
        }
    }

    for (size_t i = 0; i < cfg.flatItems.size(); i++) {
        auto const& item = cfg.flatItems[i];
        if (item.parent.empty()) {
            continue;
        }
        std::wstring lowerParent = ToLower(item.parent);
        auto it = idToIndex.find(lowerParent);
        if (it == idToIndex.end()) {
            outError = L"Item '" + item.id + L"' references unknown parent '" +
                       item.parent + L"'.";
            return false;
        }
        auto const& parentItem = cfg.flatItems[it->second];
        if (!parentItem.isMenu && !IsShellClsidCommand(parentItem.command)) {
            outError = L"Item '" + item.id + L"' has parent '" + item.parent +
                       L"', which is not a dropdown menu.";
            return false;
        }

        std::unordered_set<std::wstring> seen;
        seen.insert(ToLower(item.id));
        std::wstring cur = lowerParent;
        while (!cur.empty()) {
            if (!seen.insert(cur).second) {
                outError = L"Cyclic parent menu chain detected involving '" +
                           item.id + L"'.";
                return false;
            }
            auto curIt = idToIndex.find(cur);
            if (curIt == idToIndex.end()) {
                break;
            }
            cur = ToLower(cfg.flatItems[curIt->second].parent);
        }
    }

    return true;
}

// Read UTF-16 text from the Windows clipboard safely with brief lock-contention
// retries
static bool TryReadClipboardTextW(std::wstring& outText) {
    outText.clear();
    if (!IsClipboardFormatAvailable(CF_UNICODETEXT)) {
        return true;
    }
    bool opened = false;
    for (int attempt = 0; attempt < 5; attempt++) {
        if (OpenClipboard(nullptr)) {
            opened = true;
            break;
        }
        Sleep(10);
    }
    if (!opened) {
        return false;
    }

    HANDLE hData = GetClipboardData(CF_UNICODETEXT);
    if (hData) {
        SIZE_T byteSize = GlobalSize(hData);
        if (const WCHAR* ptr = static_cast<const WCHAR*>(GlobalLock(hData))) {
            size_t maxChars =
                std::min<size_t>(byteSize / sizeof(WCHAR), 262144);
            size_t len = wcsnlen(ptr, maxChars);
            outText.assign(ptr, len);
            GlobalUnlock(hData);
        }
    }
    CloseClipboard();
    return true;
}

// Write UTF-16 text to the Windows clipboard safely with a valid owner HWND
static bool TryWriteClipboardTextW(std::wstring const& text) {
    HWND hOwner = CreateWindowExW(0, L"STATIC", nullptr, 0, 0, 0, 0, 0,
                                  HWND_MESSAGE, nullptr, nullptr, nullptr);
    bool opened = false;
    for (int attempt = 0; attempt < 5; attempt++) {
        if (OpenClipboard(hOwner)) {
            opened = true;
            break;
        }
        Sleep(10);
    }
    if (!opened) {
        if (hOwner) {
            DestroyWindow(hOwner);
        }
        return false;
    }

    bool ok = false;
    size_t bytes = (text.size() + 1) * sizeof(WCHAR);
    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (hMem) {
        if (void* dst = GlobalLock(hMem)) {
            memcpy(dst, text.c_str(), bytes);
            GlobalUnlock(hMem);
            EmptyClipboard();
            if (SetClipboardData(CF_UNICODETEXT, hMem)) {
                ok = true;
            } else {
                GlobalFree(hMem);
            }
        } else {
            GlobalFree(hMem);
        }
    }
    CloseClipboard();
    if (hOwner) {
        DestroyWindow(hOwner);
    }
    return ok;
}

// Handle a single authenticated HTTP request on the temporary 127.0.0.1
// settings server
static void HandleSettingsHttpClient(SOCKET clientSock,
                                     uint16_t boundPort,
                                     std::string const& expectedToken) {
    DWORD timeoutMs = 3000;
    setsockopt(clientSock, SOL_SOCKET, SO_RCVTIMEO,
               reinterpret_cast<const char*>(&timeoutMs), sizeof(timeoutMs));
    setsockopt(clientSock, SOL_SOCKET, SO_SNDTIMEO,
               reinterpret_cast<const char*>(&timeoutMs), sizeof(timeoutMs));

    std::string raw;
    raw.reserve(4096);
    char buf[4096];
    size_t headerEnd = std::string::npos;

    while (raw.size() < 16384) {
        int n = recv(clientSock, buf, sizeof(buf), 0);
        if (n <= 0) {
            break;
        }
        raw.append(buf, static_cast<size_t>(n));
        headerEnd = raw.find("\r\n\r\n");
        if (headerEnd != std::string::npos) {
            break;
        }
    }

    if (headerEnd == std::string::npos) {
        return;
    }

    size_t lineEnd = raw.find("\r\n");
    if (lineEnd == std::string::npos) {
        return;
    }

    std::string_view reqLine(raw.data(), lineEnd);
    size_t sp1 = reqLine.find(' ');
    size_t sp2 = (sp1 != std::string_view::npos) ? reqLine.find(' ', sp1 + 1)
                                                 : std::string_view::npos;
    if (sp1 == std::string_view::npos || sp2 == std::string_view::npos) {
        return;
    }

    std::string method(reqLine.substr(0, sp1));
    std::string_view fullTarget = reqLine.substr(sp1 + 1, sp2 - sp1 - 1);
    std::string path;
    std::string_view query;
    size_t qPos = fullTarget.find('?');
    if (qPos != std::string_view::npos) {
        path = std::string(fullTarget.substr(0, qPos));
        query = fullTarget.substr(qPos + 1);
    } else {
        path = std::string(fullTarget);
    }

    std::string hostHeader;
    std::string tokenHeader;
    size_t contentLength = 0;

    size_t hPos = lineEnd + 2;
    while (hPos < headerEnd) {
        size_t next = raw.find("\r\n", hPos);
        if (next == std::string::npos || next > headerEnd) {
            next = headerEnd;
        }
        std::string_view line(raw.data() + hPos, next - hPos);
        size_t colon = line.find(':');
        if (colon != std::string_view::npos) {
            std::string_view hName = line.substr(0, colon);
            std::string_view hVal = line.substr(colon + 1);
            while (!hVal.empty() &&
                   (hVal.front() == ' ' || hVal.front() == '\t')) {
                hVal.remove_prefix(1);
            }
            if (_strnicmp(hName.data(), "Host", 4) == 0 && hName.size() == 4) {
                hostHeader = std::string(hVal);
            } else if (_strnicmp(hName.data(), "X-Auth-Token", 12) == 0 &&
                       hName.size() == 12) {
                tokenHeader = std::string(hVal);
            } else if (_strnicmp(hName.data(), "Content-Length", 14) == 0 &&
                       hName.size() == 14) {
                contentLength = static_cast<size_t>(
                    std::strtoull(std::string(hVal).c_str(), nullptr, 10));
            }
        }
        hPos = next + 2;
    }

    // Enforce Host header bound strictly to 127.0.0.1:<port> (blocks DNS
    // rebinding)
    std::string expectedHost = "127.0.0.1:" + std::to_string(boundPort);
    if (!hostHeader.empty() && hostHeader != expectedHost) {
        SendHttpResponse(clientSock, 403, "Forbidden", "text/plain",
                         "Invalid host", 12);
        return;
    }

    // Serve static app favicon before token check so Edge/Chrome --app renders
    // taskbar icon
    if (method == "GET" && (path == "/favicon.png" || path == "/favicon.ico")) {
        auto const& png = GetSettingsAppIconPng();
        if (!png.empty()) {
            SendHttpResponse(clientSock, 200, "OK", "image/png",
                             reinterpret_cast<const char*>(png.data()),
                             png.size());
        } else {
            SendHttpResponse(clientSock, 204, "No Content", "text/plain",
                             nullptr, 0);
        }
        return;
    }

    // Verify per-session random authentication token via header or query string
    std::string providedToken =
        !tokenHeader.empty() ? tokenHeader : GetQueryParam(query, "token");
    if (providedToken != expectedToken) {
        SendHttpResponse(clientSock, 403, "Forbidden", "text/plain",
                         "Unauthorized", 12);
        return;
    }

    if (contentLength > 2 * 1024 * 1024) {
        SendHttpResponse(clientSock, 413, "Payload Too Large", "text/plain",
                         "Payload too large", 17);
        return;
    }

    size_t bodyStart = headerEnd + 4;
    while (raw.size() < bodyStart + contentLength) {
        int n = recv(clientSock, buf, sizeof(buf), 0);
        if (n <= 0) {
            break;
        }
        raw.append(buf, static_cast<size_t>(n));
    }
    std::string_view body(raw.data() + bodyStart,
                          std::min(contentLength, raw.size() - bodyStart));

    // Handle shutdown beacon without resetting grace timer
    if (method == "POST" && path == "/api/shutdown") {
        {
            std::lock_guard<std::mutex> lock(g_settingsServer.mutex);
            g_settingsServer.shutdownDeadlineTick = GetTickCount64() + 2500;
        }
        SendHttpResponse(clientSock, 204, "No Content", "text/plain", nullptr,
                         0);
        return;
    }

    // Any live activity cancels a pending refresh grace timer and extends idle
    // timeout
    {
        std::lock_guard<std::mutex> lock(g_settingsServer.mutex);
        g_settingsServer.clientConnected = true;
        g_settingsServer.lastActivityTick = GetTickCount64();
        g_settingsServer.shutdownDeadlineTick = 0;
    }

    if (method == "GET" && (path == "/" || path == "/index.html")) {
        std::string_view html = GetSettingsGuiHtml();
        SendHttpResponse(clientSock, 200, "OK", "text/html; charset=utf-8",
                         html.data(), html.size(),
                         "Content-Security-Policy: default-src 'self' "
                         "'unsafe-inline' data:; "
                         "img-src 'self' data:;\r\n");
        return;
    }

    if (method == "POST" && path == "/api/ping") {
        SendHttpResponse(clientSock, 204, "No Content", "text/plain", nullptr,
                         0);
        return;
    }

    if (method == "GET" && path == "/api/config") {
        bool loadedFromJson = false;
        bool useGuiJson = true;
        ConfigSnapshot snap =
            CaptureCurrentConfigSnapshot(&loadedFromJson, &useGuiJson);
        SendJsonResponse(
            clientSock, 200, "OK",
            SerializeConfigToJson(snap, true, loadedFromJson, useGuiJson));
        return;
    }

    if (method == "POST" && path == "/api/config") {
        std::wstring wideBody = Utf8ToWide(body);
        JsonValue parsed;
        ConfigSnapshot newSnap;
        if (!ParseJson(wideBody, &parsed) ||
            !TryParseConfigFromJson(parsed, newSnap, false)) {
            JsonValue err = JsonValue::MakeObject();
            err.Set(L"ok", JsonValue::MakeBool(false));
            err.Set(L"error",
                    JsonValue::MakeString(L"Invalid configuration JSON"));
            SendJsonResponse(clientSock, 400, "Bad Request", err);
            return;
        }

        std::wstring validationError;
        if (!ValidateConfigSnapshot(newSnap, validationError)) {
            JsonValue err = JsonValue::MakeObject();
            err.Set(L"ok", JsonValue::MakeBool(false));
            err.Set(L"error", JsonValue::MakeString(validationError));
            SendJsonResponse(clientSock, 400, "Bad Request", err);
            return;
        }

        if (!SaveConfigSnapshotAtomic(newSnap)) {
            JsonValue err = JsonValue::MakeObject();
            err.Set(L"ok", JsonValue::MakeBool(false));
            err.Set(L"error",
                    JsonValue::MakeString(L"Failed to write config.json"));
            SendJsonResponse(clientSock, 500, "Internal Server Error", err);
            return;
        }

        bool useGuiJson = true;
        {
            std::lock_guard<std::mutex> lock(g_settings.mutex);
            useGuiJson = g_settings.useGuiJson;
        }

        if (useGuiJson) {
            ApplyConfigSnapshotToGlobal(newSnap, true, true);
            RefreshAllExplorerWindows();
        }

        JsonValue ok = JsonValue::MakeObject();
        ok.Set(L"ok", JsonValue::MakeBool(true));
        ok.Set(L"applied", JsonValue::MakeBool(useGuiJson));
        if (!useGuiJson) {
            ok.Set(L"warning",
                   JsonValue::MakeString(
                       L"Saved config.json, but Explorer is using 'Windhawk "
                       L"settings only'. Switch Configuration source to 'Auto' "
                       L"in Windhawk to apply."));
        }
        ok.Set(L"config",
               SerializeConfigToJson(newSnap, true, useGuiJson, useGuiJson));
        SendJsonResponse(clientSock, 200, "OK", ok);
        return;
    }

    if (method == "POST" && path == "/api/import-windhawk") {
        bool useGuiJson = true;
        ConfigSnapshot whSnap = ReadWindhawkSettingsSnapshot(&useGuiJson);
        JsonValue res = JsonValue::MakeObject();
        res.Set(L"ok", JsonValue::MakeBool(true));
        res.Set(L"config",
                SerializeConfigToJson(whSnap, true, false, useGuiJson));
        SendJsonResponse(clientSock, 200, "OK", res);
        return;
    }

    if (method == "POST" && path == "/api/reset-defaults") {
        std::wstring cfgPath = GetConfigFilePath();
        if (!cfgPath.empty()) {
            DeleteFileW(cfgPath.c_str());
        }
        LoadSettings();
        RefreshAllExplorerWindows();

        bool loadedFromJson = false;
        bool useGuiJson = true;
        ConfigSnapshot snap =
            CaptureCurrentConfigSnapshot(&loadedFromJson, &useGuiJson);
        JsonValue res = JsonValue::MakeObject();
        res.Set(L"ok", JsonValue::MakeBool(true));
        res.Set(L"config",
                SerializeConfigToJson(snap, true, loadedFromJson, useGuiJson));
        SendJsonResponse(clientSock, 200, "OK", res);
        return;
    }

    if (method == "GET" && path == "/api/shell-extensions") {
        SendJsonResponse(clientSock, 200, "OK",
                         ScanInstalledShellExtensionsJson());
        return;
    }

    if (method == "GET" && path == "/api/icon") {
        std::wstring iconParam = Utf8ToWide(GetQueryParam(query, "icon"));
        std::wstring cmdParam = Utf8ToWide(GetQueryParam(query, "cmd"));
        std::string themeParam = GetQueryParam(query, "theme");
        bool isDark =
            themeParam.empty() ? IsDarkThemeActive() : (themeParam == "dark");

        std::vector<uint8_t> bytes;
        std::string contentType;
        if (TryResolveIconHttpBytes(iconParam, cmdParam, isDark, bytes,
                                    contentType) &&
            !bytes.empty()) {
            SendHttpResponse(clientSock, 200, "OK", contentType.c_str(),
                             reinterpret_cast<const char*>(bytes.data()),
                             bytes.size());
        } else {
            SendHttpResponse(clientSock, 204, "No Content", "text/plain",
                             nullptr, 0);
        }
        return;
    }

    if (method == "POST" && path == "/api/browse") {
        std::wstring mode = Utf8ToWide(GetQueryParam(query, "mode"));
        JsonValue res = JsonValue::MakeObject();
        if (g_settingsServer.browseDialogOpen.exchange(true)) {
            res.Set(L"ok", JsonValue::MakeBool(false));
            res.Set(L"busy", JsonValue::MakeBool(true));
            SendJsonResponse(clientSock, 200, "OK", res);
            return;
        }

        std::wstring pickedPath;
        bool picked = OpenNativeFilePicker(mode, pickedPath);
        g_settingsServer.browseDialogOpen = false;

        res.Set(L"ok", JsonValue::MakeBool(picked));
        if (picked) {
            res.Set(L"path", JsonValue::MakeString(pickedPath));
        } else {
            res.Set(L"cancelled", JsonValue::MakeBool(true));
        }
        SendJsonResponse(clientSock, 200, "OK", res);
        return;
    }

    if (method == "GET" && path == "/api/clipboard") {
        std::wstring clipText;
        bool ok = TryReadClipboardTextW(clipText);
        JsonValue res = JsonValue::MakeObject();
        res.Set(L"ok", JsonValue::MakeBool(ok));
        res.Set(L"text", JsonValue::MakeString(std::move(clipText)));
        SendJsonResponse(clientSock, 200, "OK", res);
        return;
    }

    if (method == "POST" && path == "/api/clipboard") {
        std::wstring wideBody = Utf8ToWide(body);
        JsonValue parsed;
        if (!ParseJson(wideBody, &parsed) ||
            parsed.type != JsonValue::Type::Object) {
            SendHttpResponse(clientSock, 400, "Bad Request", "text/plain",
                             "Invalid JSON", 12);
            return;
        }
        std::wstring clipText = parsed.GetString(L"text", L"");
        bool ok = TryWriteClipboardTextW(clipText);
        JsonValue res = JsonValue::MakeObject();
        res.Set(L"ok", JsonValue::MakeBool(ok));
        SendJsonResponse(clientSock, 200, "OK", res);
        return;
    }

    SendHttpResponse(clientSock, 404, "Not Found", "text/plain", "Not Found",
                     9);
}

// Background thread running the ephemeral 127.0.0.1 HTTP server until closed or
// idle
static DWORD WINAPI SettingsServerThreadProc(LPVOID) {
    ComApartmentScope comScope(COINIT_APARTMENTTHREADED |
                               COINIT_DISABLE_OLE1DDE);
    auto signalStartupFailed = []() {
        {
            std::lock_guard<std::mutex> lock(g_settingsServer.mutex);
            g_settingsServer.running = false;
            g_settingsServer.ready = false;
        }
        g_settingsServer.readyCv.notify_all();
    };

    WsaScope wsaScope;
    if (!wsaScope.initialized) {
        signalStartupFailed();
        return 0;
    }

    SOCKET listenSock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listenSock == INVALID_SOCKET) {
        signalStartupFailed();
        return 0;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = 0;  // Ephemeral free loopback port

    sockaddr_in boundAddr{};
    int boundLen = sizeof(boundAddr);
    if (bind(listenSock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) !=
            0 ||
        listen(listenSock, 16) != 0 ||
        getsockname(listenSock, reinterpret_cast<sockaddr*>(&boundAddr),
                    &boundLen) != 0) {
        closesocket(listenSock);
        signalStartupFailed();
        return 0;
    }

    uint16_t boundPort = ntohs(boundAddr.sin_port);
    std::string token = GenerateSessionToken();
    ULONGLONG startTick = GetTickCount64();

    {
        std::lock_guard<std::mutex> lock(g_settingsServer.mutex);
        g_settingsServer.listenSocket = listenSock;
        g_settingsServer.port = boundPort;
        g_settingsServer.token = token;
        g_settingsServer.ready = true;
        g_settingsServer.clientConnected = false;
        g_settingsServer.lastActivityTick = startTick;
        g_settingsServer.shutdownDeadlineTick = 0;
    }
    g_settingsServer.readyCv.notify_all();

    Wh_Log(L"Settings GUI loopback server listening on 127.0.0.1:%u",
           boundPort);

    while (!g_unloading) {
        {
            std::lock_guard<std::mutex> lock(g_settingsServer.mutex);
            if (g_settingsServer.stopRequested) {
                break;
            }
            ULONGLONG now = GetTickCount64();
            if (g_settingsServer.shutdownDeadlineTick > 0 &&
                now >= g_settingsServer.shutdownDeadlineTick) {
                break;
            }
            ULONGLONG idleLimit =
                g_settingsServer.clientConnected ? 600000ULL : 120000ULL;
            if (!g_settingsServer.browseDialogOpen &&
                now > g_settingsServer.lastActivityTick &&
                (now - g_settingsServer.lastActivityTick) >= idleLimit) {
                break;
            }
        }

        fd_set readSet;
        FD_ZERO(&readSet);
        FD_SET(listenSock, &readSet);
        timeval tv{};
        tv.tv_sec = 0;
        tv.tv_usec = 200000;  // 200ms responsive shutdown polling

        int ready = select(0, &readSet, nullptr, nullptr, &tv);
        if (ready == SOCKET_ERROR) {
            break;
        }
        if (ready == 0) {
            continue;
        }

        SOCKET clientSock = accept(listenSock, nullptr, nullptr);
        if (clientSock == INVALID_SOCKET) {
            continue;
        }

        HandleSettingsHttpClient(clientSock, boundPort, token);
        closesocket(clientSock);
    }

    bool shouldCloseSocket = false;
    {
        std::lock_guard<std::mutex> lock(g_settingsServer.mutex);
        if (g_settingsServer.listenSocket == listenSock) {
            g_settingsServer.listenSocket = INVALID_SOCKET;
            shouldCloseSocket = true;
        }
        g_settingsServer.port = 0;
        g_settingsServer.token.clear();
        g_settingsServer.ready = false;
        g_settingsServer.running = false;
        g_settingsServer.stopRequested = false;
    }
    g_settingsServer.readyCv.notify_all();
    if (shouldCloseSocket) {
        closesocket(listenSock);
    }
    Wh_Log(L"Settings GUI loopback server stopped");
    return 0;
}

// Resolve Microsoft Edge or Chromium path for frameless `--app` Settings window
// launch
static std::wstring FindAppModeBrowserPath() {
    static constexpr PCWSTR kCandidates[] = {
        L"msedge.exe",
        L"%ProgramFiles(x86)%\\Microsoft\\Edge\\Application\\msedge.exe",
        L"%ProgramFiles%\\Microsoft\\Edge\\Application\\msedge.exe",
        L"chrome.exe",
        L"brave.exe",
    };

    for (PCWSTR cand : kCandidates) {
        std::wstring resolved = ResolveCommandPath(cand);
        if (!resolved.empty() && PathFileExistsW(resolved.c_str())) {
            return resolved;
        }
    }
    return L"";
}

// Locate an open Settings GUI app window by its title (optionally skipping a
// stale HWND)
static HWND FindSettingsGuiWindow(HWND ignoreWnd = nullptr) {
    struct FindCtx {
        HWND ignore;
        HWND found;
    } ctx{ignoreWnd, nullptr};

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto* c = reinterpret_cast<FindCtx*>(lParam);
            if (hWnd == c->ignore || !IsWindowVisible(hWnd)) {
                return TRUE;
            }
            WCHAR title[256]{};
            if (GetWindowTextW(hWnd, title, ARRAYSIZE(title)) > 0 &&
                wcsstr(title,
                       L"Dynamic Explorer Command Bar \u2014 Settings") !=
                    nullptr) {
                c->found = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&ctx));
    return ctx.found;
}

// Start the ephemeral loopback server (if needed) and open the Settings GUI
// maximized
static void OpenSettingsGui(HWND /*hExplorerWnd*/) {
    if (g_unloading) {
        return;
    }

    RunShellWorkOnWorkerThread([]() {
        uint16_t port = 0;
        std::string token;
        bool needWait = false;
        bool wasAlreadyRunning = false;

        {
            std::lock_guard<std::mutex> lock(g_settingsServer.mutex);
            // Reap a previously finished server thread before starting a fresh
            // session
            if (g_settingsServer.thread && !g_settingsServer.running) {
                WaitForSingleObject(g_settingsServer.thread, 2000);
                CloseHandle(g_settingsServer.thread);
                g_settingsServer.thread = nullptr;
            }

            if (g_settingsServer.running && g_settingsServer.ready &&
                g_settingsServer.port > 0) {
                wasAlreadyRunning = true;
                port = g_settingsServer.port;
                token = g_settingsServer.token;
                g_settingsServer.lastActivityTick = GetTickCount64();
                g_settingsServer.shutdownDeadlineTick = 0;
            } else if (g_settingsServer.running) {
                needWait = true;
            } else {
                g_settingsServer.stopRequested = false;
                g_settingsServer.running = true;
                g_settingsServer.ready = false;
                g_settingsServer.port = 0;
                needWait = true;
                g_settingsServer.thread = CreateThread(
                    nullptr, 0, SettingsServerThreadProc, nullptr, 0, nullptr);
                if (!g_settingsServer.thread) {
                    g_settingsServer.running = false;
                    return;
                }
            }
        }

        // Reuse and maximize an already-open Settings window instead of
        // spawning a duplicate
        if (wasAlreadyRunning) {
            if (HWND hExisting = FindSettingsGuiWindow()) {
                ShowWindow(hExisting, SW_SHOWMAXIMIZED);
                SetForegroundWindow(hExisting);
                return;
            }
        }

        if (needWait) {
            std::unique_lock<std::mutex> lock(g_settingsServer.mutex);
            g_settingsServer.readyCv.wait_for(
                lock, std::chrono::seconds(2), []() {
                    return g_settingsServer.ready ||
                           !g_settingsServer.running ||
                           g_settingsServer.stopRequested || g_unloading.load();
                });
            port = g_settingsServer.port;
            token = g_settingsServer.token;
        }

        if (port == 0 || token.empty() || g_unloading) {
            return;
        }

        std::wstring url = L"http://127.0.0.1:" + std::to_wstring(port) +
                           L"/?token=" + Utf8ToWide(token);

        HWND hPreExisting = FindSettingsGuiWindow();
        std::wstring browser = FindAppModeBrowserPath();
        if (!browser.empty()) {
            std::wstring params =
                L"--app=" + QuoteArg(url) + L" --start-maximized";
            ShellExecuteW(nullptr, L"open", browser.c_str(), params.c_str(),
                          nullptr, SW_SHOWMAXIMIZED);
        } else {
            ShellExecuteW(nullptr, L"open", url.c_str(), nullptr, nullptr,
                          SW_SHOWMAXIMIZED);
        }

        // Wait for the new Settings window and re-confirm maximized state
        // across Edge's initial layout settle
        HWND hSettingsWnd = nullptr;
        for (int attempt = 0; attempt < 40 && !g_unloading; attempt++) {
            Sleep(100);
            hSettingsWnd = FindSettingsGuiWindow(hPreExisting);
            if (hSettingsWnd) {
                break;
            }
        }
        if (hSettingsWnd) {
            ShowWindow(hSettingsWnd, SW_SHOWMAXIMIZED);
            SetForegroundWindow(hSettingsWnd);
            for (int settle = 0; settle < 5 && !g_unloading; settle++) {
                Sleep(120);
                if (!IsWindow(hSettingsWnd)) {
                    break;
                }
                if (!IsZoomed(hSettingsWnd)) {
                    ShowWindow(hSettingsWnd, SW_SHOWMAXIMIZED);
                }
            }
        }
    });
}

// Stop the on-demand loopback server cleanly during Wh_ModUninit
static void StopSettingsServer() {
    HANDLE threadToJoin = nullptr;

    {
        std::lock_guard<std::mutex> lock(g_settingsServer.mutex);
        g_settingsServer.stopRequested = true;
        if (g_settingsServer.listenSocket != INVALID_SOCKET) {
            closesocket(g_settingsServer.listenSocket);
            g_settingsServer.listenSocket = INVALID_SOCKET;
        }
        threadToJoin = g_settingsServer.thread;
        g_settingsServer.thread = nullptr;
    }
    g_settingsServer.readyCv.notify_all();

    if (threadToJoin) {
        WaitForSingleObject(threadToJoin, 3000);
        CloseHandle(threadToJoin);
    }
}

// ============================================================================
// Embedded 100% Offline Fluent Settings GUI (HTML / CSS / JS)
// ============================================================================

// Assemble and cache the embedded offline Fluent Settings GUI document once
static std::string_view GetSettingsGuiHtml() {
    static const std::string kHtml = std::string(R"DECB_UI_HEAD(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Dynamic Explorer Command Bar — Settings</title>
<link rel="icon" type="image/png" sizes="64x64" href="/favicon.png">
<style>
:root {
  color-scheme: light;
  --bg: #f3f3f3;
  --surface: #ffffff;
  --surface-alt: #fbfbfb;
  --surface-hover: rgba(0, 0, 0, 0.045);
  --surface-active: rgba(0, 103, 192, 0.09);
  --border: rgba(0, 0, 0, 0.09);
  --border-strong: rgba(0, 0, 0, 0.16);
  --text: #1a1a1a;
  --text-sec: #5c5c5c;
  --accent: #0067c0;
  --accent-hover: #005a9e;
  --accent-text: #ffffff;
  --danger: #c42b1c;
  --danger-bg: rgba(196, 43, 28, 0.1);
  --success: #0f7b0f;
  --success-bg: #dff6dd;
  --warn: #9d5d00;
  --warn-bg: #fff4ce;
  --err-bg: #fde7e9;
  --cmdbar-bg: #f6f6f6;
  --flyout-bg: #ffffff;
  --sel-bg: rgba(0, 103, 192, 0.22);
  --sel-text: #1a1a1a;
  --scroll-thumb: rgba(0, 0, 0, 0.22);
  --scroll-thumb-hover: rgba(0, 0, 0, 0.38);
  --shadow-sm: 0 2px 6px rgba(0, 0, 0, 0.06);
  --shadow-lg: 0 12px 32px rgba(0, 0, 0, 0.18);
  --radius: 8px;
  --ease: cubic-bezier(0.1, 0.9, 0.2, 1);
  --ease-spring: cubic-bezier(0.16, 1, 0.3, 1);
}
[data-theme="dark"] {
  color-scheme: dark;
  --bg: #202020;
  --surface: #2b2b2b;
  --surface-alt: #252525;
  --surface-hover: rgba(255, 255, 255, 0.06);
  --surface-active: rgba(96, 205, 255, 0.13);
  --border: rgba(255, 255, 255, 0.09);
  --border-strong: rgba(255, 255, 255, 0.17);
  --text: #f3f3f3;
  --text-sec: #a6a6a6;
  --accent: #60cdff;
  --accent-hover: #7ad6ff;
  --accent-text: #001a29;
  --danger: #ff99a4;
  --danger-bg: rgba(255, 153, 164, 0.14);
  --success: #6ccb5f;
  --success-bg: #1e3522;
  --warn: #fce100;
  --warn-bg: #3b3116;
  --err-bg: #442126;
  --cmdbar-bg: #1c1c1c;
  --flyout-bg: #2c2c2c;
  --sel-bg: rgba(96, 205, 255, 0.32);
  --sel-text: #ffffff;
  --scroll-thumb: rgba(255, 255, 255, 0.2);
  --scroll-thumb-hover: rgba(255, 255, 255, 0.36);
  --shadow-sm: 0 2px 8px rgba(0, 0, 0, 0.28);
  --shadow-lg: 0 14px 36px rgba(0, 0, 0, 0.55);
}
* {
  box-sizing: border-box;
  scrollbar-width: thin;
  scrollbar-color: var(--scroll-thumb) transparent;
}
::-webkit-scrollbar { width: 7px; height: 7px; }
::-webkit-scrollbar-track { background: transparent; }
::-webkit-scrollbar-thumb {
  background: var(--scroll-thumb);
  border-radius: 99px;
  border: 1.5px solid transparent;
  background-clip: content-box;
}
::-webkit-scrollbar-thumb:hover { background: var(--scroll-thumb-hover); background-clip: content-box; }
::-webkit-scrollbar-corner { background: transparent; }
::selection { background: var(--sel-bg); color: var(--sel-text); }
input, textarea { caret-color: var(--accent); }

@media (prefers-reduced-motion: reduce) {
  *, *::before, *::after { animation-duration: 0.01ms !important; transition-duration: 0.01ms !important; }
}

html, body {
  margin: 0; padding: 0; height: 100%;
  font-family: "Segoe UI Variable", "Segoe UI", system-ui, sans-serif;
  font-size: 13.5px; color: var(--text); background: var(--bg);
  overflow: hidden; user-select: none;
  transition: background 200ms var(--ease), color 200ms var(--ease);
}
.fluent {
  font-family: "Segoe Fluent Icons", "Segoe MDL2 Assets", sans-serif;
  font-size: 15px; line-height: 1; display: inline-flex;
  align-items: center; justify-content: center;
}
.app { display: flex; flex-direction: column; height: 100vh; }

/* Top Header + Disconnected Banner + Live Preview */
.topbar {
  display: flex; align-items: center; justify-content: space-between;
  gap: 12px; padding: 10px 16px; background: var(--surface);
  border-bottom: 1px solid var(--border); flex-shrink: 0;
}
.brand { display: flex; align-items: center; gap: 10px; min-width: 0; }
.brand-icon {
  width: 30px; height: 30px; display: flex; align-items: center;
  justify-content: center; flex-shrink: 0;
}
.brand-icon img { width: 28px; height: 28px; object-fit: contain; display: block; }
.brand-title { font-size: 16px; font-weight: 600; white-space: nowrap; overflow: hidden; text-overflow: ellipsis; }
.brand-sub { font-size: 11.5px; color: var(--text-sec); }
.top-actions { display: flex; align-items: center; gap: 8px; flex-shrink: 0; }

.conn-banner {
  display: none; align-items: center; justify-content: space-between; gap: 12px;
  padding: 9px 16px; background: var(--err-bg); border-bottom: 1px solid var(--danger);
  color: var(--text); font-size: 13px; flex-shrink: 0;
  animation: slideDown 200ms var(--ease-spring);
}
.conn-banner.show { display: flex; }

.preview-strip {
  padding: 10px 16px 12px; background: var(--surface-alt);
  border-bottom: 1px solid var(--border); flex-shrink: 0;
}
.preview-head {
  display: flex; align-items: center; justify-content: space-between;
  gap: 10px; margin-bottom: 8px; flex-wrap: wrap;
}
.preview-title {
  font-size: 11.5px; font-weight: 600; text-transform: uppercase;
  letter-spacing: 0.05em; color: var(--text-sec);
  display: flex; align-items: center; gap: 6px;
}
.preview-controls { display: flex; align-items: center; gap: 8px; flex-wrap: wrap; }
.cmdbar-shell {
  display: flex; align-items: center; justify-content: space-between; gap: 8px;
  min-height: 44px; padding: 4px 10px; border-radius: var(--radius);
  background: var(--cmdbar-bg); border: 1px solid var(--border);
  overflow-x: auto; overflow-y: visible; position: relative;
}
.cmdbar-group { display: flex; align-items: center; gap: 2px; flex-shrink: 0; }
.cmd-btn {
  display: inline-flex; align-items: center; gap: 6px; height: 32px;
  padding: 0 8px; border-radius: 5px; border: 1px solid transparent;
  background: transparent; color: var(--text); font: inherit; font-size: 12.5px;
  cursor: pointer; white-space: nowrap;
  transition: background 140ms var(--ease), border-color 140ms var(--ease),
              opacity 140ms var(--ease), transform 100ms var(--ease);
}
.cmd-btn:hover { background: var(--surface-hover); }
.cmd-btn:active { transform: scale(0.96); }
.cmd-btn.custom.selected-btn {
  background: var(--surface-active); border-color: var(--accent);
}
.cmd-btn.disabled-btn { opacity: 0.38; }
.cmd-btn img { width: 16px; height: 16px; object-fit: contain; display: block; }
.cmd-sep {
  width: 1px; height: 18px; background: var(--border-strong); margin: 0 4px; flex-shrink: 0;
}
.cmd-caret { font-size: 10px; opacity: 0.75; margin-left: -2px; }

/* Floating Preview Flyout & Custom Fluent Context Menu */
.preview-flyout, .ctx-menu {
  position: fixed; z-index: 950; min-width: 196px; max-width: 320px;
  padding: 4px; border-radius: 8px; background: var(--flyout-bg);
  border: 1px solid var(--border-strong); box-shadow: var(--shadow-lg);
  transform-origin: top left;
  animation: flyIn 170ms var(--ease-spring);
}
.ctx-menu { display: none; z-index: 1050; min-width: 188px; }
.ctx-menu.open { display: block; }
@keyframes flyIn {
  from { opacity: 0; transform: translateY(-6px) scale(0.96); }
  to { opacity: 1; transform: translateY(0) scale(1); }
}
@keyframes slideDown {
  from { opacity: 0; transform: translateY(-8px); }
  to { opacity: 1; transform: translateY(0); }
}
@keyframes fadeTab {
  from { opacity: 0; transform: translateY(10px); }
  to { opacity: 1; transform: translateY(0); }
}
@keyframes editorIn {
  from { opacity: 0; transform: translateY(6px); }
  to { opacity: 1; transform: translateY(0); }
}
@keyframes modalIn {
  from { opacity: 0; transform: scale(0.95) translateY(8px); }
  to { opacity: 1; transform: scale(1) translateY(0); }
}
.fly-item {
  display: flex; align-items: center; gap: 9px; width: 100%;
  padding: 7px 10px; border-radius: 5px; border: none; background: transparent;
  color: var(--text); font: inherit; font-size: 12.5px; text-align: left;
  cursor: pointer; transition: background 110ms var(--ease), transform 80ms;
}
.fly-item:hover { background: var(--surface-hover); }
.fly-item:active { transform: scale(0.98); }
.fly-item.disabled { opacity: 0.42; pointer-events: none; }
.fly-item.danger { color: var(--danger); }
.fly-item.danger:hover { background: var(--danger-bg); }
.fly-item img { width: 15px; height: 15px; object-fit: contain; }
.fly-sep { height: 1px; background: var(--border); margin: 4px 6px; }
.fly-badge {
  margin-left: auto; font-size: 10.5px; padding: 1px 6px; border-radius: 99px;
  background: var(--surface-active); color: var(--accent);
}
.fly-shortcut {
  margin-left: auto; padding-left: 18px; font-size: 11px; color: var(--text-sec);
}

/* Main Workspace */
.workspace { display: flex; flex: 1; min-height: 0; overflow: hidden; }
.sidebar {
  width: 214px; padding: 10px 8px; background: var(--surface-alt);
  border-right: 1px solid var(--border); display: flex; flex-direction: column;
  gap: 3px; flex-shrink: 0; overflow-y: auto;
}
.nav-btn {
  display: flex; align-items: center; gap: 10px; width: 100%;
  padding: 9px 12px; border-radius: 6px; border: none; background: transparent;
  color: var(--text); font: inherit; font-size: 13px; font-weight: 500;
  cursor: pointer; text-align: left; position: relative;
  transition: background 160ms var(--ease), color 160ms var(--ease), transform 90ms;
}
.nav-btn:hover { background: var(--surface-hover); }
.nav-btn:active { transform: scale(0.98); }
.nav-btn.active { background: var(--surface-active); color: var(--accent); font-weight: 600; }
.nav-btn::before {
  content: ""; position: absolute; left: 2px; top: 50%; bottom: 50%;
  width: 3px; border-radius: 3px; background: var(--accent); opacity: 0;
  transition: top 200ms var(--ease-spring), bottom 200ms var(--ease-spring), opacity 160ms;
}
.nav-btn.active::before { top: 8px; bottom: 8px; opacity: 1; }
.nav-count {
  margin-left: auto; font-size: 11px; padding: 1px 7px; border-radius: 99px;
  background: var(--surface-hover); color: var(--text-sec);
}
.sidebar-bottom {
  margin-top: auto; padding-top: 8px; border-top: 1px solid var(--border);
  display: flex; flex-direction: column; gap: 4px;
}
.sidebar-foot {
  padding: 2px 12px 4px; font-size: 11px; color: var(--text-sec);
}
.about-hero { display: flex; align-items: center; gap: 14px; flex-wrap: wrap; }
.about-hero img { width: 48px; height: 48px; object-fit: contain; }
.about-grid { display: grid; grid-template-columns: repeat(auto-fit, minmax(260px, 1fr)); gap: 12px; margin-top: 14px; }
.about-kv { display: flex; justify-content: space-between; gap: 10px; padding: 7px 0; border-bottom: 1px solid var(--border); font-size: 12.5px; }
.about-kv:last-child { border-bottom: none; }
.about-k { color: var(--text-sec); }
.about-v { font-weight: 500; text-align: right; word-break: break-all; user-select: text; }
.about-link { color: var(--accent); text-decoration: none; display: inline-flex; align-items: center; gap: 5px; }
.about-link:hover { text-decoration: underline; }
.kbd { font-family: Consolas, monospace; font-size: 11.5px; padding: 1px 6px; border-radius: 4px; border: 1px solid var(--border-strong); background: var(--surface); }

.content { flex: 1; min-width: 0; overflow-y: auto; padding: 16px 20px 64px; }
.tab-pane { display: none; }
.tab-pane.active { display: block; animation: fadeTab 230ms var(--ease-spring); }

/* Validation Summary Banner */
.val-banner {
  display: none; margin-bottom: 14px; padding: 12px 14px; border-radius: var(--radius);
  background: var(--err-bg); border: 1.5px solid var(--danger);
}
.val-banner.show { display: block; animation: slideDown 200ms var(--ease-spring); }
.val-head {
  display: flex; align-items: center; justify-content: space-between;
  font-weight: 600; font-size: 13.5px; margin-bottom: 6px;
}
.val-list { margin: 0; padding: 0; list-style: none; display: flex; flex-direction: column; gap: 5px; }
.val-item { display: flex; align-items: center; justify-content: space-between; gap: 10px; font-size: 12.5px; }

/* Panels & Section Headings */
.split-grid {
  display: grid; grid-template-columns: minmax(290px, 370px) minmax(0, 1fr);
  gap: 16px; align-items: start;
}
.panel {
  background: var(--surface); border: 1px solid var(--border);
  border-radius: var(--radius); box-shadow: var(--shadow-sm);
}
.panel.editor-anim { animation: editorIn 200ms var(--ease-spring); }
.panel-head {
  display: flex; align-items: center; justify-content: space-between; gap: 8px;
  padding: 12px 14px; border-bottom: 1px solid var(--border); flex-wrap: wrap;
}
.section-title { font-size: 16.5px; font-weight: 600; letter-spacing: -0.01em; }
.panel-body { padding: 14px; }

/* Tree List & Animated Collapsible Sub-items */
.tree-list { padding: 6px; max-height: calc(100vh - 295px); overflow-y: auto; }
.tree-row-wrap { margin-bottom: 2px; }
.tree-row {
  display: flex; align-items: center; gap: 6px; padding: 7px 8px;
  border-radius: 6px; border: 1px solid transparent; cursor: pointer;
  transition: background 140ms var(--ease), border-color 140ms var(--ease), transform 90ms;
}
.tree-row:hover { background: var(--surface-hover); }
.tree-row.selected { background: var(--surface-active); border-color: var(--accent); }
.tree-row.drag-over { border-top: 2px solid var(--accent); background: var(--surface-active); }
.tree-row.dragging { opacity: 0.45; }
.drag-handle { cursor: grab; color: var(--text-sec); padding: 2px; font-size: 13px; flex-shrink: 0; }
.chev-btn {
  width: 20px; height: 20px; border: none; background: transparent;
  color: var(--text-sec); border-radius: 4px; cursor: pointer;
  display: inline-flex; align-items: center; justify-content: center; flex-shrink: 0;
  transition: transform 200ms var(--ease-spring), background 120ms, color 120ms;
}
.chev-btn:hover { background: var(--surface-hover); color: var(--text); }
.chev-btn.collapsed { transform: rotate(-90deg); }
.chev-spacer { width: 20px; flex-shrink: 0; }
.tree-children {
  display: grid;
  grid-template-rows: 1fr;
  opacity: 1;
  transition: grid-template-rows 220ms var(--ease-spring), opacity 180ms var(--ease);
}
.tree-children.collapsed {
  grid-template-rows: 0fr;
  opacity: 0;
  pointer-events: none;
}
.tree-children-inner { overflow: hidden; min-height: 0; }

.row-ico { width: 20px; height: 20px; display: inline-flex; align-items: center; justify-content: center; flex-shrink: 0; }
.row-ico img { width: 16px; height: 16px; object-fit: contain; }
.row-main { min-width: 0; flex: 1; }
.row-title { font-weight: 500; white-space: nowrap; overflow: hidden; text-overflow: ellipsis; }
.row-sub { font-size: 11px; color: var(--text-sec); white-space: nowrap; overflow: hidden; text-overflow: ellipsis; }
.row-tags { display: flex; gap: 4px; flex-shrink: 0; }
.tag {
  font-size: 10.5px; padding: 1px 6px; border-radius: 99px;
  background: var(--surface-hover); color: var(--text-sec); border: 1px solid var(--border);
}
.tag.accent { background: var(--surface-active); color: var(--accent); border-color: transparent; }
.tag.warn { background: var(--warn-bg); color: var(--warn); border-color: transparent; }
.row-order-btns { display: flex; gap: 2px; opacity: 0; transition: opacity 140ms var(--ease); }
.tree-row:hover .row-order-btns, .tree-row.selected .row-order-btns { opacity: 1; }
.inline-editor-slot { margin: 6px 0 10px 0; }

/* Buttons, Inputs, Chips & NumberBox */
.btn {
  display: inline-flex; align-items: center; justify-content: center; gap: 6px;
  padding: 6px 12px; border-radius: 6px; border: 1px solid var(--border-strong);
  background: var(--surface); color: var(--text); font: inherit; font-size: 12.5px;
  font-weight: 500; cursor: pointer;
  transition: background 150ms var(--ease), border-color 150ms var(--ease),
              opacity 150ms var(--ease), transform 90ms var(--ease), box-shadow 150ms var(--ease);
}
.btn:hover:not(:disabled) { background: var(--surface-hover); }
.btn:active:not(:disabled) { transform: scale(0.97); }
.btn:disabled { opacity: 0.5; cursor: default; }
.btn.primary { background: var(--accent); color: var(--accent-text); border-color: transparent; font-weight: 600; }
.btn.primary:hover:not(:disabled) { background: var(--accent-hover); box-shadow: 0 2px 10px rgba(0, 103, 192, 0.28); }
.btn.danger { color: var(--danger); border-color: transparent; background: var(--danger-bg); }
.btn.danger:hover:not(:disabled) { filter: brightness(1.06); }
.btn.sm { padding: 4px 9px; font-size: 12px; }
.btn.icon-only { padding: 4px 6px; min-width: 26px; }

.input, .select, .textarea {
  width: 100%; padding: 6px 9px; border-radius: 5px;
  border: 1px solid var(--border-strong); background: var(--surface-alt);
  color: var(--text); font: inherit; font-size: 13px; outline: none; user-select: text;
  transition: border-color 140ms var(--ease), box-shadow 140ms var(--ease);
}
.input:focus, .select:focus, .textarea:focus {
  border-color: var(--accent); box-shadow: 0 0 0 1px var(--accent);
}
.input.invalid, .select.invalid {
  border-color: var(--danger); box-shadow: 0 0 0 1px var(--danger);
}
.textarea { min-height: 150px; font-family: Consolas, "Cascadia Mono", monospace; font-size: 12px; resize: vertical; }
.select-sm { width: auto; padding: 4px 8px; font-size: 12px; }
.input-row { display: flex; gap: 6px; align-items: center; }

.numbox {
  display: inline-flex; align-items: center; border-radius: 6px;
  border: 1px solid var(--border-strong); background: var(--surface);
  overflow: hidden; transition: opacity 150ms var(--ease), border-color 150ms var(--ease);
}
.numbox:focus-within { border-color: var(--accent); box-shadow: 0 0 0 1px var(--accent); }
.numbox.is-disabled { opacity: 0.45; pointer-events: none; }
.numbox-btn {
  width: 32px; height: 32px; border: none; background: transparent; color: var(--text);
  cursor: pointer; display: inline-flex; align-items: center; justify-content: center;
  transition: background 110ms, transform 80ms;
}
.numbox-btn:hover { background: var(--surface-hover); }
.numbox-btn:active { transform: scale(0.92); }
.numbox-input {
  width: 68px; height: 32px; border: none; border-left: 1px solid var(--border);
  border-right: 1px solid var(--border); background: var(--surface-alt);
  color: var(--text); text-align: center; font: inherit; font-weight: 600;
  font-variant-numeric: tabular-nums; outline: none; user-select: text;
}
.numbox-input::-webkit-inner-spin-button,
.numbox-input::-webkit-outer-spin-button { -webkit-appearance: none; margin: 0; }
.numbox-unit { padding: 0 9px; font-size: 12px; color: var(--text-sec); border-right: 1px solid var(--border); }

.form-grid { display: grid; grid-template-columns: repeat(2, minmax(0, 1fr)); gap: 12px; }
.field { display: flex; flex-direction: column; gap: 5px; }
.field.full { grid-column: 1 / -1; }
.field label { font-size: 12px; font-weight: 500; color: var(--text-sec); display: flex; justify-content: space-between; align-items: center; }
.hint { font-size: 11.5px; color: var(--text-sec); line-height: 1.4; }
.chips { display: flex; flex-wrap: wrap; gap: 4px; margin-top: 2px; }
.chip {
  font-size: 11px; padding: 2px 8px; border-radius: 99px;
  border: 1px solid var(--border); background: var(--surface-alt);
  color: var(--text-sec); cursor: pointer; font-family: Consolas, monospace;
  transition: background 120ms var(--ease), color 120ms var(--ease),
              border-color 120ms var(--ease), transform 80ms;
}
.chip:hover { background: var(--surface-active); color: var(--accent); border-color: var(--accent); }
.chip:active { transform: scale(0.95); }
.chip.active {
  background: var(--accent); color: var(--accent-text);
  border-color: var(--accent); font-weight: 600;
}

/* Fluent Toggle Switch */
.toggle-row {
  display: flex; align-items: center; justify-content: space-between; gap: 12px;
  padding: 11px 14px; border-radius: 6px; background: var(--surface-alt);
  border: 1px solid var(--border);
  transition: border-color 140ms var(--ease), background 140ms var(--ease);
}
.toggle-row:hover { border-color: var(--border-strong); }
.toggle-row + .toggle-row { margin-top: 8px; }
.toggle-info { min-width: 0; }
.toggle-title { font-weight: 500; font-size: 13.5px; }
.toggle-desc { font-size: 12px; color: var(--text-sec); margin-top: 2px; }
.switch { position: relative; width: 40px; height: 20px; flex-shrink: 0; display: inline-block; }
.switch input { opacity: 0; width: 0; height: 0; }
.slider {
  position: absolute; inset: 0; border-radius: 99px; cursor: pointer;
  background: transparent; border: 1px solid var(--text-sec);
  transition: background 180ms var(--ease), border-color 180ms var(--ease);
}
.slider::before {
  content: ""; position: absolute; width: 12px; height: 12px; left: 3px; top: 50%;
  transform: translate(0, -50%);
  border-radius: 50%; background: var(--text-sec);
  transition: transform 200ms var(--ease-spring), background 160ms var(--ease), width 120ms;
}
.switch:active .slider::before { width: 14px; }
.switch input:checked + .slider { background: var(--accent); border-color: var(--accent); }
.switch input:checked + .slider::before { transform: translate(20px, -50%); background: var(--accent-text); }
.switch:active input:checked + .slider::before { transform: translate(18px, -50%); }
.switch-inline { display: inline-flex; align-items: center; gap: 8px; cursor: pointer; font-size: 12.5px; }
.toggles-grid { display: grid; grid-template-columns: repeat(2, minmax(0, 1fr)); gap: 8px; }

/* Built-in Buttons & Shell Extensions */
.builtin-grid { display: grid; grid-template-columns: repeat(auto-fill, minmax(340px, 1fr)); gap: 10px; }
.builtin-card {
  display: flex; align-items: center; gap: 10px; padding: 10px 12px;
  background: var(--surface-alt); border: 1px solid var(--border); border-radius: var(--radius);
  transition: border-color 140ms var(--ease), transform 140ms var(--ease);
}
.builtin-card:hover { border-color: var(--border-strong); }
.builtin-name { font-weight: 500; min-width: 112px; flex-shrink: 0; font-size: 13px; }
.hide-wrap { display: inline-flex; align-items: center; gap: 6px; flex-shrink: 0; font-size: 11.5px; color: var(--text-sec); }
.ext-list { display: flex; flex-direction: column; gap: 8px; }
.ext-card {
  display: flex; align-items: center; justify-content: space-between; gap: 12px;
  padding: 11px 14px; background: var(--surface-alt); border: 1px solid var(--border);
  border-radius: var(--radius);
  transition: border-color 140ms var(--ease), transform 140ms var(--ease);
}
.ext-card:hover { border-color: var(--border-strong); transform: translateY(-1px); }
.ext-meta { min-width: 0; flex: 1; }
.ext-title { font-weight: 600; display: flex; align-items: center; gap: 8px; flex-wrap: wrap; }
.ext-guid { font-family: Consolas, monospace; font-size: 11.5px; color: var(--text-sec); margin-top: 2px; word-break: break-all; user-select: text; }

/* Glyph Picker Modal */
.modal-backdrop {
  position: fixed; inset: 0; background: rgba(0, 0, 0, 0.5); z-index: 1000;
  display: none; align-items: center; justify-content: center; padding: 16px;
}
.modal-backdrop.open { display: flex; }
.modal {
  width: min(640px, 100%); max-height: 82vh; background: var(--surface);
  border: 1px solid var(--border-strong); border-radius: 10px; box-shadow: var(--shadow-lg);
  display: flex; flex-direction: column; overflow: hidden;
  animation: modalIn 200ms var(--ease-spring);
}
.glyph-grid {
  display: grid; grid-template-columns: repeat(auto-fill, minmax(74px, 1fr));
  gap: 6px; padding: 12px; overflow-y: auto;
}
.glyph-cell {
  display: flex; flex-direction: column; align-items: center; gap: 4px;
  padding: 8px 4px; border-radius: 6px; border: 1px solid var(--border);
  background: var(--surface-alt); color: var(--text); cursor: pointer;
  transition: background 120ms, border-color 120ms, transform 100ms;
}
.glyph-cell:hover { background: var(--surface-active); border-color: var(--accent); transform: translateY(-1px); }
.glyph-cell .fluent { font-size: 20px; }
.glyph-cell span:last-child { font-size: 10px; color: var(--text-sec); text-align: center; }

/* High-Contrast Bottom-Center Fluent InfoBar Toast */
.toast {
  position: fixed; left: 50%; bottom: 20px; z-index: 1100;
  min-width: 280px; max-width: min(560px, calc(100vw - 32px));
  display: flex; align-items: center; gap: 10px;
  padding: 11px 14px; border-radius: 8px;
  box-shadow: var(--shadow-lg); font-size: 13px; font-weight: 500;
  opacity: 0; transform: translateX(-50%) translateY(18px) scale(0.97); pointer-events: none;
  transition: opacity 200ms var(--ease), transform 220ms var(--ease-spring);
}
.toast.show { opacity: 1; transform: translateX(-50%) translateY(0) scale(1); pointer-events: auto; }
.toast.ok { background: var(--success-bg); border: 1.5px solid var(--success); color: var(--text); }
.toast.ok .toast-ico { color: var(--success); }
.toast.err { background: var(--err-bg); border: 1.5px solid var(--danger); color: var(--text); }
.toast.err .toast-ico { color: var(--danger); }
.toast.warn { background: var(--warn-bg); border: 1.5px solid var(--warn); color: var(--text); }
.toast.warn .toast-ico { color: var(--warn); }
.toast-msg { flex: 1; line-height: 1.35; }
.toast-close {
  border: none; background: transparent; color: var(--text-sec); cursor: pointer;
  padding: 2px 5px; border-radius: 4px;
}
.toast-close:hover { background: var(--surface-hover); color: var(--text); }
.empty-state { padding: 28px 16px; text-align: center; color: var(--text-sec); }

@media (max-width: 960px) {
  .workspace { flex-direction: column; }
  .sidebar {
    width: 100%; flex-direction: row; border-right: none;
    border-bottom: 1px solid var(--border); padding: 6px 10px; overflow-x: auto;
  }
  .nav-btn { width: auto; white-space: nowrap; padding: 7px 10px; }
  .nav-btn::before { left: 50%; right: 50%; top: auto; bottom: 1px; width: auto; height: 2.5px; transition: left 200ms var(--ease-spring), right 200ms var(--ease-spring), opacity 160ms; }
  .nav-btn.active::before { left: 8px; right: 8px; top: auto; bottom: 1px; }
  .sidebar-bottom { margin-top: 0; padding-top: 0; border-top: none; flex-direction: row; }
  .sidebar-foot { display: none; }
  .split-grid { grid-template-columns: 1fr; }
  .tree-list { max-height: none; }
  #editorDock { display: none; }
  .form-grid, .toggles-grid { grid-template-columns: 1fr; }
}
</style>
</head>
)DECB_UI_HEAD") + std::string(R"DECB_UI_BODY(<body>
<div class="app">
  <header class="topbar">
    <div class="brand">
      <div class="brand-icon"><img src="/favicon.png" alt=""></div>
      <div>
        <div class="brand-title">Dynamic Explorer Command Bar</div>
        <div class="brand-sub" id="statusSubtitle">Loading configuration...</div>
      </div>
    </div>
    <div class="top-actions">
      <button class="btn sm" id="btnThemeToggle" title="Toggle preview & UI theme">
        <span class="fluent">&#xE793;</span><span id="themeLabel">Theme</span>
      </button>
      <button class="btn sm" id="btnReload" title="Discard unsaved edits">
        <span class="fluent">&#xE72C;</span>Reload
      </button>
      <button class="btn" id="btnSave" disabled title="Save config.json and refresh all File Explorer windows (Ctrl+S)">
        <span class="fluent">&#xE74E;</span><span id="saveLabel">Saved</span>
      </button>
    </div>
  </header>

  <div class="conn-banner" id="connBanner">
    <div style="display:flex;align-items:center;gap:9px">
      <span class="fluent" style="color:var(--danger);font-size:16px">&#xEA39;</span>
      <span><b>Disconnected from File Explorer.</b> The mod was unloaded or the session timed out — close this window and reopen Settings from Explorer to save changes.</span>
    </div>
    <button class="btn sm" id="btnRetryConn">Retry</button>
  </div>

  <section class="preview-strip">
    <div class="preview-head">
      <div class="preview-title">
        <span class="fluent">&#xE8A1;</span> Live Command Bar Preview
      </div>
      <div class="preview-controls">
        <label style="font-size:12px;color:var(--text-sec)">Simulate selection:</label>
        <select class="select select-sm" id="simSelect">
          <option value="none">Nothing selected (Folder: Projects)</option>
          <option value="single_rar">Single .rar (Archive.rar)</option>
          <option value="multi_arch">Multiple archives (2 files: .rar, .zip)</option>
          <option value="single_txt">Single .txt (Notes.txt)</option>
          <option value="single_img">Single image (Photo.png)</option>
          <option value="single_folder">Single folder (SubFolder)</option>
          <option value="mixed">Mixed (Report.pdf + Assets folder)</option>
          <option value="recycle">Recycle Bin (2 items)</option>
        </select>
      </div>
    </div>
    <div class="cmdbar-shell" id="previewBar"></div>
  </section>

  <div class="workspace">
    <nav class="sidebar" id="sidebarNav">
      <button class="nav-btn active" data-tab="toolbar">
        <span class="fluent">&#xE8FD;</span><span>Toolbar &amp; Menus</span>
        <span class="nav-count" id="navItemCount">0</span>
      </button>
      <button class="nav-btn" data-tab="shellext">
        <span class="fluent">&#xE7B8;</span><span>Shell Extensions</span>
      </button>
      <button class="nav-btn" data-tab="builtin">
        <span class="fluent">&#xE8A9;</span><span>Built-in Buttons</span>
      </button>
      <button class="nav-btn" data-tab="layout">
        <span class="fluent">&#xE9E9;</span><span>Layout &amp; Behavior</span>
      </button>
      <button class="nav-btn" data-tab="backup">
        <span class="fluent">&#xE8B5;</span><span>Import &amp; Export</span>
      </button>
      <div class="sidebar-bottom">
        <button class="nav-btn" data-tab="about">
          <span class="fluent">&#xE946;</span><span>About</span>
          <span class="nav-count">v1.2.0</span>
        </button>
        <div class="sidebar-foot" id="sidebarFoot">100% Offline • Localhost</div>
      </div>
    </nav>
    </nav>

    <main class="content">
      <div class="val-banner" id="valBanner">
        <div class="val-head">
          <span><span class="fluent" style="color:var(--danger);margin-right:6px">&#xEA39;</span>Fix these issues before saving:</span>
          <button class="btn sm" id="btnCloseVal">Dismiss</button>
        </div>
        <ul class="val-list" id="valList"></ul>
      </div>

      <!-- TAB 1: Toolbar & Menus -->
      <section class="tab-pane active" id="tab-toolbar">
        <div class="split-grid">
          <div class="panel">
            <div class="panel-head">
              <input class="input" id="itemSearch" placeholder="Filter items..." style="flex:1;min-width:110px">
              <button class="btn sm primary" id="btnAddButton" title="Add a new button"><span class="fluent">&#xE710;</span>Button</button>
              <button class="btn sm primary" id="btnAddMenu" title="Add a new dropdown menu"><span class="fluent">&#xE710;</span>Menu</button>
            </div>
            <div class="tree-list" id="treeList"></div>
          </div>
          <div id="editorDock"></div>
        </div>
      </section>

      <!-- TAB 2: Shell Extensions -->
      <section class="tab-pane" id="tab-shellext">
        <div class="panel" style="margin-bottom:12px">
          <div class="panel-head">
            <div class="section-title">Installed Shell Extensions</div>
            <div class="input-row" style="flex:1;max-width:340px">
              <input class="input" id="extSearch" placeholder="Search WinRAR, 7-Zip, PowerToys...">
              <button class="btn sm" id="btnScanExt"><span class="fluent">&#xE72C;</span>Rescan</button>
            </div>
          </div>
          <div class="panel-body">
            <div class="hint" style="margin-bottom:10px">Discovered classic (IContextMenu) and Windows 11 (IExplorerCommand) handlers. Click <b>Add as Dropdown</b> to host any handler natively on your toolbar.</div>
            <div class="ext-list" id="extList"><div class="empty-state">Click to scan installed shell extensions...</div></div>
          </div>
        </div>
      </section>

      <!-- TAB 3: Built-in Buttons -->
      <section class="tab-pane" id="tab-builtin">
        <div class="panel" style="margin-bottom:14px">
          <div class="panel-head"><div class="section-title">Built-in Explorer Buttons — Hide &amp; Shorten Labels</div></div>
          <div class="panel-body">
            <div class="hint" style="margin-bottom:12px">Type a custom label to shorten default button text, or flip the <b>Hide</b> switch to collapse a button from File Explorer.</div>
            <div class="builtin-grid" id="builtinGrid"></div>
          </div>
        </div>
        <div class="panel">
          <div class="panel-head"><div class="section-title">Built-in Separators &amp; Overflow Menu</div></div>
          <div class="panel-body" id="builtinExtras"></div>
        </div>
      </section>

      <!-- TAB 4: Layout & Behavior -->
      <section class="tab-pane" id="tab-layout">
        <div class="panel">
          <div class="panel-head"><div class="section-title">Command Bar Placement &amp; Interaction</div></div>
          <div class="panel-body" id="layoutBody"></div>
        </div>
      </section>

      <!-- TAB 5: Import & Export -->
      <section class="tab-pane" id="tab-backup">
        <div class="panel" style="margin-bottom:14px">
          <div class="panel-head"><div class="section-title">JSON Configuration &amp; Windhawk Migration</div></div>
          <div class="panel-body">
            <div class="hint" id="configPathHint" style="margin-bottom:12px"></div>
            <div style="display:flex;flex-wrap:wrap;gap:8px;margin-bottom:14px">
              <button class="btn primary" id="btnExportJson"><span class="fluent">&#xE896;</span>Download config.json</button>
              <button class="btn" id="btnImportJsonFile"><span class="fluent">&#xE8E5;</span>Import JSON File...</button>
              <input type="file" id="jsonFileInput" accept=".json,application/json" style="display:none">
              <button class="btn" id="btnImportWindhawk"><span class="fluent">&#xE895;</span>Load from Windhawk Settings</button>
              <button class="btn danger" id="btnResetDefaults"><span class="fluent">&#xE74D;</span>Delete config.json &amp; Reset</button>
            </div>
            <div class="field">
              <label><span>Paste JSON to Import</span><button class="btn sm" id="btnApplyPastedJson">Apply Pasted JSON</button></label>
              <textarea class="textarea" id="pasteJsonArea" placeholder='Paste exported config.json content here...'></textarea>
            </div>
          </div>
        </div>
        <div class="panel">
          <div class="panel-head">
            <div class="section-title">Export as Windhawk Settings YAML</div>
            <div style="display:flex;gap:6px">
              <button class="btn sm" id="btnCopyYaml"><span class="fluent">&#xE8C8;</span>Copy YAML</button>
              <button class="btn sm" id="btnDownloadYaml"><span class="fluent">&#xE896;</span>Download .yaml</button>
            </div>
          </div>
          <div class="panel-body">
            <textarea class="textarea" id="yamlExportArea" readonly></textarea>
          </div>
        </div>
      </section>

      <!-- TAB 6: About -->
      <section class="tab-pane" id="tab-about">
        <div class="panel" style="margin-bottom:14px">
          <div class="panel-body">
            <div class="about-hero">
              <img src="/favicon.png" alt="">
              <div style="flex:1;min-width:200px">
                <div style="display:flex;align-items:center;gap:8px;flex-wrap:wrap">
                  <span class="section-title" style="font-size:18px">Dynamic Explorer Command Bar</span>
                  <span class="tag accent" id="aboutVer">v1.2.0</span>
                  <span class="tag">MIT License</span>
                </div>
                <div class="hint" style="margin-top:4px">
                  Customize the Windows 11 File Explorer command bar with custom buttons, nested dropdowns, standalone native shell extension menus, silent launchers, and an offline visual Settings GUI.
                </div>
              </div>
              <div style="display:flex;gap:8px;flex-wrap:wrap">
                <a class="btn sm primary" href="https://github.com/ArvindSaini978/my-windhawk-mods" target="_blank" rel="noopener" style="text-decoration:none">
                  <span class="fluent">&#xE774;</span>GitHub Repo
                </a>
                <button class="btn sm" id="btnCopyCfgPath"><span class="fluent">&#xE8C8;</span>Copy Config Path</button>
              </div>
            </div>
          </div>
        </div>

        <div class="about-grid">
          <div class="panel">
            <div class="panel-head"><div class="section-title">Environment &amp; Storage</div></div>
            <div class="panel-body" id="aboutEnvBody"></div>
          </div>
          <div class="panel">
            <div class="panel-head"><div class="section-title">Keyboard Shortcuts</div></div>
            <div class="panel-body">
              <div class="about-kv"><span class="about-k">Save &amp; Apply</span><span class="about-v"><span class="kbd">Ctrl</span> + <span class="kbd">S</span></span></div>
              <div class="about-kv"><span class="about-k">Reload Config</span><span class="about-v"><span class="kbd">Ctrl</span> + <span class="kbd">R</span> / <span class="kbd">F5</span></span></div>
              <div class="about-kv"><span class="about-k">Close Menu / Picker</span><span class="about-v"><span class="kbd">Esc</span></span></div>
              <div class="about-kv"><span class="about-k">Item Quick Actions</span><span class="about-v">Right-click any item</span></div>
            </div>
          </div>
        </div>

        <div class="panel" style="margin-top:14px">
          <div class="panel-head"><div class="section-title">Author &amp; Credits</div></div>
          <div class="panel-body">
            <div class="about-kv"><span class="about-k">Created &amp; Maintained by</span><span class="about-v"><a class="about-link" href="https://github.com/ArvindSaini978" target="_blank" rel="noopener">ArvindSaini978<span class="fluent" style="font-size:11px">&#xE8A7;</span></a></span></div>
            <div class="about-kv"><span class="about-k">Extended from</span><span class="about-v">Explorer Command Bar by DanRotaru (MIT)</span></div>
            <div class="about-kv"><span class="about-k">Token Expansion &amp; Thread Dispatch</span><span class="about-v">Explorer Custom Shortcuts &amp; Maxim Fomin</span></div>
          </div>
        </div>
      </section>
    </main>
  </div>
</div>

<div class="panel" id="editorCard" style="display:none"></div>
<div class="ctx-menu" id="ctxMenu" role="menu"></div>

<div class="modal-backdrop" id="glyphModal">
  <div class="modal">
    <div class="panel-head">
      <div class="section-title">Segoe Fluent Icons Picker</div>
      <div class="input-row">
        <input class="input" id="glyphSearch" placeholder="Search icon name or hex..." style="width:210px">
        <button class="btn sm" id="btnCloseGlyph">Close</button>
      </div>
    </div>
    <div class="glyph-grid" id="glyphGrid"></div>
  </div>
</div>

<div class="toast" id="toast" role="status" aria-live="polite">
  <span class="fluent toast-ico" id="toastIco">&#xE73E;</span>
  <span class="toast-msg" id="toastMsg"></span>
  <button class="toast-close fluent" id="toastClose" title="Dismiss">&#xE711;</button>
</div>
<script>
)DECB_UI_BODY") + std::string(R"DECB_UI_JS1(
(() => {
  const TOKEN = new URLSearchParams(location.search).get('token') || '';
  const $ = id => document.getElementById(id);
  const EDITOR_CARD = $('editorCard');

  // Ordered to match Windows 11 File Explorer's real command bar layout
  const BUILTIN_DEFS = [
    { key: 'new', name: 'New', glyph: 'E710', defaultLabel: 'New', hasLabel: true, hideInRecycle: true },
    { key: 'cut', name: 'Cut', glyph: 'E8C6', defaultLabel: '' },
    { key: 'copy', name: 'Copy', glyph: 'E8C8', defaultLabel: '' },
    { key: 'paste', name: 'Paste', glyph: 'E77F', defaultLabel: '' },
    { key: 'rename', name: 'Rename', glyph: 'E8AC', defaultLabel: '' },
    { key: 'share', name: 'Share', glyph: 'E72D', defaultLabel: '' },
    { key: 'delete', name: 'Delete', glyph: 'E74D', defaultLabel: '' },
    { key: 'sort', name: 'Sort', glyph: 'E8CB', defaultLabel: 'Sort', hasLabel: true },
    { key: 'view', name: 'View', glyph: 'E8A9', defaultLabel: 'View', hasLabel: true },
    { key: 'setAsBackground', name: 'Set as background', glyph: 'E91B', defaultLabel: 'Set as background', hasLabel: true, ctx: 'img' },
    { key: 'rotateLeft', name: 'Rotate left', glyph: 'E7A7', defaultLabel: 'Rotate left', hasLabel: true, ctx: 'img' },
    { key: 'rotateRight', name: 'Rotate right', glyph: 'E7A6', defaultLabel: 'Rotate right', hasLabel: true, ctx: 'img' },
    { key: 'extractAll', name: 'Extract all', glyph: 'E8B7', defaultLabel: 'Extract all', hasLabel: true, ctx: 'arch' },
    { key: 'emptyRecycleBin', name: 'Empty Recycle Bin', glyph: 'E74D', defaultLabel: 'Empty Recycle Bin', hasLabel: true, ctx: 'recycle' },
    { key: 'restoreAll', name: 'Restore all', glyph: 'E777', defaultLabel: 'Restore all items', hasLabel: true, ctx: 'recycle' },
    { key: 'restoreSelected', name: 'Restore selected', glyph: 'E7A7', defaultLabel: 'Restore the selected items', hasLabel: true, ctx: 'recycle' },
    { key: 'details', name: 'Details pane', glyph: 'E9F9', defaultLabel: 'Details', hasLabel: true, secondary: true }
  ];

  const EXTRA_HIDES = [
    { key: 'separatorAfterNew', name: 'Separator after New', desc: 'Hide vertical divider after the New button.' },
    { key: 'separatorAfterDelete', name: 'Separator after Delete', desc: 'Hide vertical divider after the Delete button.' },
    { key: 'separatorAfterView', name: 'Separator after View', desc: 'Hide vertical divider after the View button.' },
    { key: 'moreOptions', name: 'See more (...)', desc: 'Hide the built-in overflow menu button on the main bar.' }
  ];

  const FLUENT_GLYPHS = [
    ['E713','Settings'],['E7AC','Open With'],['E7B8','Package / Archive'],['E70D','Chevron Menu'],
    ['E710','Add / Plus'],['E74D','Delete'],['E8AC','Rename'],['E8C8','Copy'],
    ['E8C6','Cut'],['E77F','Paste'],['E72D','Share'],['E756','Terminal / CMD'],
    ['E943','Code / Script'],['E8EF','Calculator'],['E8A5','Document'],['E8B7','Folder'],
    ['E8DA','Folder Open'],['E838','Folder Fill'],['E8A1','Preview Pane'],['E9F9','Details Pane'],
    ['E72C','Refresh'],['E721','Search'],['E74E','Save'],['E896','Download'],
    ['E898','Upload'],['E8E5','Open File'],['E71B','Link'],['E72E','Lock'],
    ['E785','Unlock'],['E734','Star / Favorite'],['E735','Star Filled'],['E70F','Edit'],
    ['E8FD','Bulleted List'],['E8CB','Sort'],['E8A9','View / Grid'],['E774','Globe / Web'],
    ['E768','Play'],['E769','Pause'],['E8D6','Audio / Music'],['E714','Video'],
    ['E91B','Picture / Image'],['E722','Camera'],['E890','Eye / View'],['E946','Info'],
    ['E7BA','Warning'],['E8FB','Checkmark'],['E711','Close / X'],['E7A7','Undo'],
    ['E7A6','Redo'],['E8AB','Switch / Swap'],['E8EC','Find Replace'],['E8D2','Font / Case'],
    ['E9E9','Dock / Layout'],['E770','App / Tools'],['E7C3','Page'],['E8B5','History / Backup'],
    ['E90F','Wrench / Repair'],['E7F4','Monitor'],['E749','Print'],['E790','Palette / Theme']
  ];

  const PARAM_TOKENS = [
    '%sel%', '%sel_each%', '%sel_each_seq%', '%1', '%path%', '%base%',
    '%file_name%', '%item_dir%', '%name%', '%ext%', '%c%', '%d_name%', '%p%'
  ];
  const FILTER_CHIPS = [
    'selected', 'none', 'files', 'folders', 'mixed', 'single', 'multi',
    'single_file', 'multi_file', 'only(rar, zip, 7z)', '-exe', 'hide'
  ];
  const KNOWN_INTERNALS = new Set(['settings', 'openwith', 'folderoptions', 'togglepreview', 'toggledetails']);

  const SIM_PRESETS = {
    none: { count: 0, fileCount: 0, folderCount: 0, extensions: [], paths: [], first: '', firstIsDir: false, folder: 'C:\\Users\\Demo\\Projects', dName: 'Projects', ctx: '' },
    single_rar: { count: 1, fileCount: 1, folderCount: 0, extensions: ['rar'], paths: ['C:\\Users\\Demo\\Projects\\Archive.rar'], first: 'Archive.rar', firstIsDir: false, folder: 'C:\\Users\\Demo\\Projects', dName: 'Projects', ctx: 'arch' },
    multi_arch: { count: 2, fileCount: 2, folderCount: 0, extensions: ['rar', 'zip'], paths: ['C:\\Users\\Demo\\Projects\\Archive.rar', 'C:\\Users\\Demo\\Projects\\Backup.zip'], first: 'Archive.rar', firstIsDir: false, folder: 'C:\\Users\\Demo\\Projects', dName: 'Projects', ctx: 'arch' },
    single_txt: { count: 1, fileCount: 1, folderCount: 0, extensions: ['txt'], paths: ['C:\\Users\\Demo\\Projects\\Notes.txt'], first: 'Notes.txt', firstIsDir: false, folder: 'C:\\Users\\Demo\\Projects', dName: 'Projects', ctx: '' },
    single_img: { count: 1, fileCount: 1, folderCount: 0, extensions: ['png'], paths: ['C:\\Users\\Demo\\Projects\\Photo.png'], first: 'Photo.png', firstIsDir: false, folder: 'C:\\Users\\Demo\\Projects', dName: 'Projects', ctx: 'img' },
    single_folder: { count: 1, fileCount: 0, folderCount: 1, extensions: ['folder'], paths: ['C:\\Users\\Demo\\Projects\\SubFolder'], first: 'SubFolder', firstIsDir: true, folder: 'C:\\Users\\Demo\\Projects', dName: 'Projects', ctx: '' },
    mixed: { count: 2, fileCount: 1, folderCount: 1, extensions: ['pdf', 'folder'], paths: ['C:\\Users\\Demo\\Projects\\Report.pdf', 'C:\\Users\\Demo\\Projects\\Assets'], first: 'Report.pdf', firstIsDir: false, folder: 'C:\\Users\\Demo\\Projects', dName: 'Projects', ctx: '' },
    recycle: { count: 2, fileCount: 2, folderCount: 0, extensions: ['txt', 'zip'], paths: ['C:\\$Recycle.Bin\\Old.txt'], first: 'Old.txt', firstIsDir: false, folder: '', dName: 'Recycle Bin', ctx: 'recycle' }
  };

  let state = null;
  let meta = {};
  let dirty = false;
  let selectedIdx = -1;
  let collapsedIds = new Set();
  let installedExts = null;
  let openFlyoutEl = null;
  let openFlyoutIdx = -1;
  let dragIndex = -1;
  let toastTimer = null;
  let pingFailures = 0;
  let disconnected = false;

  function esc(s) {
    return String(s ?? '').replace(/[&<>"']/g, m => ({ '&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;' }[m]));
  }

  function showToast(msg, kind = 'ok') {
    const t = $('toast');
    $('toastIco').innerHTML = kind === 'err' ? '&#xEA39;' : (kind === 'warn' ? '&#xE7BA;' : '&#xE73E;');
    $('toastMsg').textContent = msg;
    t.className = 'toast show ' + kind;
    clearTimeout(toastTimer);
    toastTimer = setTimeout(() => t.classList.remove('show'), kind === 'err' ? 5000 : 3200);
  }
  $('toastClose').onclick = () => $('toast').classList.remove('show');

  function setDirty(v) {
    dirty = v;
    const btn = $('btnSave');
    btn.disabled = !dirty || disconnected;
    btn.classList.toggle('primary', dirty && !disconnected);
    $('saveLabel').textContent = dirty ? 'Save & Apply' : 'Saved';
  }

  function setDisconnected(isDown) {
    disconnected = isDown;
    $('connBanner').classList.toggle('show', isDown);
    if (isDown) $('statusSubtitle').textContent = 'Disconnected from File Explorer';
    else if (state) updateSubtitle();
    setDirty(dirty);
  }

  async function api(path, opts = {}) {
    const headers = Object.assign({ 'X-Auth-Token': TOKEN }, opts.headers || {});
    const res = await fetch(path, Object.assign({}, opts, { headers }));
    let data = null;
    if (res.status !== 204) {
      const ct = res.headers.get('content-type') || '';
      data = ct.includes('application/json') ? await res.json() : await res.text();
    }
    if (!res.ok) {
      const msg = (data && typeof data === 'object' && data.error) ? data.error : ('HTTP ' + res.status);
      throw new Error(msg);
    }
    return data;
  }

  function isShellClsid(cmd) {
    const s = (cmd || '').trim().toLowerCase();
    return s.startsWith('shell:clsid:') || s.startsWith('clsid:');
  }
  function isInternalCmd(cmd) {
    const s = (cmd || '').trim().toLowerCase();
    return s.startsWith('internal:') || s.startsWith('int:');
  }
  function extractHexGlyph(s) {
    let t = (s || '').trim();
    if (!t) return '';
    if (/^&#x[0-9a-fA-F]{1,4};$/i.test(t)) t = t.slice(3, -1);
    else if (/^(\\u|u\+|0x)[0-9a-fA-F]{1,4}$/i.test(t)) t = t.slice(2);
    else if (/^u[0-9a-fA-F]{4}$/i.test(t)) t = t.slice(1);
    return /^[0-9a-fA-F]{1,4}$/.test(t) ? t : '';
  }
  function looksLikeIconPath(raw) {
    const s = (raw || '').trim();
    if (!s || extractHexGlyph(s)) return false;
    if (s[0] === '@' || /[\\/:]/.test(s)) return true;
    const base = s.toLowerCase().replace(/,-?\d+$/, '');
    return /\.(exe|dll|ico|png|jpg|jpeg|bmp|svg)$/.test(base);
  }
  function resolveThemedIcon(raw) {
    const s = (raw || '').trim();
    const pipe = s.indexOf('|');
    if (pipe < 0) return s.replace(/^"|"$/g, '').trim();
    let light = s.slice(0, pipe).trim().replace(/^"|"$/g, '');
    let dark = s.slice(pipe + 1).trim().replace(/^"|"$/g, '');
    if (!light) light = dark;
    if (!dark) dark = light;
    return document.documentElement.dataset.theme === 'dark' ? dark : light;
  }
  function parseGlyphChar(s) {
    const t = (s || '').trim();
    if (!t) return '';
    if (t.length === 1) return t;
    const hex = extractHexGlyph(t);
    return hex ? String.fromCharCode(parseInt(hex, 16)) : '';
  }
  function defaultGlyphFor(cmd) {
    const c = (cmd || '').trim().toLowerCase().replace(/^int:/, 'internal:');
    if (c === 'internal:settings' || c === 'internal:folderoptions') return '\uE713';
    if (c === 'internal:openwith') return '\uE7AC';
    if (c === 'internal:togglepreview') return '\uE8A1';
    if (c === 'internal:toggledetails') return '\uE9F9';
    if (isShellClsid(c)) return '\uE7B8';
    return '\uE783';
  }
  function renderIconHtml(item, fallback = true) {
    if (item.hideIcon) return '';
    const eff = resolveThemedIcon(item.iconGlyph);
    const isPath = eff && looksLikeIconPath(eff);
    const theme = document.documentElement.dataset.theme === 'dark' ? 'dark' : 'light';
    if (isPath || (!eff && item.command && !isShellClsid(item.command) && !isInternalCmd(item.command))) {
      const q = `icon=${encodeURIComponent(item.iconGlyph || '')}&cmd=${encodeURIComponent(item.command || '')}&theme=${theme}&token=${encodeURIComponent(TOKEN)}`;
      const fb = fallback ? esc(defaultGlyphFor(item.command)) : '';
      return `<img src="/api/icon?${q}" alt="" onerror="this.outerHTML='${fb ? `<span class=fluent>${fb}</span>` : ''}'">`;
    }
    const g = !isPath ? parseGlyphChar(eff) : '';
    if (g) return `<span class="fluent">${esc(g)}</span>`;
    return fallback ? `<span class="fluent">${esc(defaultGlyphFor(item.command))}</span>` : '';
  }

  function extractBaseName(p, isDir) {
    if (!p) return '';
    const clean = p.replace(/[\\/]+$/, '');
    const name = clean.split(/[\\/]/).pop() || clean;
    if (isDir) return name;
    const dot = name.lastIndexOf('.');
    return dot > 0 ? name.slice(0, dot) : name;
  }
  function resolvePreviewLabel(raw, sim) {
    if (!raw || !raw.includes('%')) return raw || '';
    let s = raw.replace(/%%/g, '\x01');
    const base = extractBaseName(sim.first, sim.firstIsDir);
    const ext = (!sim.firstIsDir && sim.first.includes('.')) ? sim.first.slice(sim.first.lastIndexOf('.')) : '';
    const map = {
      '%count%': String(sim.count), '%c%': String(sim.count),
      '%basename%': base, '%file_name%': base, '%base%': base,
      '%name%': sim.first, '%n%': sim.first, '%1%': sim.first,
      '%ext%': ext, '%d_name%': sim.dName,
      '%item_dir%': sim.folder, '%path%': sim.folder, '%dir%': sim.folder, '%d%': sim.folder
    };
    for (const [k, v] of Object.entries(map)) s = s.split(k).join(v);
    s = s.replace(/%1(?![A-Za-z0-9_])/g, sim.first);
    return s.replace(/\x01/g, '%');
  }
  function clampText(s, max) { return s.length > max ? s.slice(0, max - 3) + '...' : s; }

  function splitFilterTokens(raw) {
    const out = [];
    const s = String(raw || '');
    let start = 0, depth = 0;
    for (let i = 0; i <= s.length; i++) {
      if (i < s.length) {
        if (s[i] === '(') depth++;
        else if (s[i] === ')' && depth > 0) depth--;
      }
      if (i === s.length || (depth === 0 && (s[i] === ',' || s[i] === ';'))) {
        const tok = s.slice(start, i).trim();
        start = i + 1;
        if (tok) out.push(tok);
      }
    }
    return out;
  }
  function normFilterTok(t) { return String(t || '').trim().toLowerCase().replace(/\s+/g, ' '); }

  function matchesFilter(pattern, sim) {
    const filter = (pattern || '').trim().replace(/^"|"$/g, '');
    if (!filter || filter === '*') return true;
    if (/(?:^|[,;+|/\s()])(hide|hidden)(?:$|[,;+|/\s()])/i.test(filter)) return false;

    const normNeg = raw => {
      let t = raw.replace(/^[-~]/, '').trim().replace(/^\./, '').toLowerCase();
      if (['dir', 'directory', 'folders'].includes(t)) return 'folder';
      if (t === 'files') return 'file';
      return t;
    };
    const matchExcl = neg => sim.count > 0 && sim.extensions.some(e =>
      e === 'folder' ? neg === 'folder' : (neg === 'file' || e === neg)
    );

    const orBranches = [], negs = [];
    for (const tok of splitFilterTokens(filter)) {
      if (/^[-~]/.test(tok) && !tok.includes('+')) negs.push(normNeg(tok));
      else orBranches.push(tok);
    }
    if (negs.some(matchExcl)) return false;
    if (!orBranches.length) return sim.count > 0;

    const evalAtom = raw => {
      let t = raw.trim().replace(/^"|"$/g, '').toLowerCase();
      if (t === 'hide' || t === 'hidden') return false;
      if (/^[-~]/.test(t)) return !matchExcl(normNeg(t));
      if (/^only[\s:=(]/.test(t)) {
        if (sim.count === 0 || sim.folderCount > 0 || sim.extensions.length !== sim.count) return false;
        const inner = t.startsWith('only(') ? t.slice(5, t.indexOf(')') > 0 ? t.indexOf(')') : t.length) : t.slice(4).replace(/^[:=]/, '');
        const allowed = inner.split(/[,;|/\s]+/).map(x => x.replace(/^\./, '').trim()).filter(Boolean);
        return allowed.length > 0 && sim.extensions.every(e => allowed.includes(e));
      }
      t = t.replace(/^\./, '');
      if (['none', 'empty', 'nothing', 'unselected'].includes(t)) return sim.count === 0;
      if (sim.count === 0) return false;
      if (['*', 'any', 'selected'].includes(t)) return true;
      if (t === 'files' || t === 'file') return sim.fileCount > 0 && sim.folderCount === 0;
      if (['folders', 'folder', 'dir', 'directory'].includes(t)) return sim.folderCount > 0 && sim.fileCount === 0;
      if (t === 'mixed' || t === 'mixed_selection') return sim.fileCount > 0 && sim.folderCount > 0;
      if (t === 'single') return sim.count === 1;
      if (t === 'multi' || t === 'multiple') return sim.count >= 2;
      if (t === 'single_file' || t === 'single_files') return sim.fileCount === 1 && sim.folderCount === 0;
      if (t === 'multi_file' || t === 'multi_files') return sim.fileCount >= 2 && sim.folderCount === 0;
      if (t === 'single_folder' || t === 'single_folders') return sim.folderCount === 1 && sim.fileCount === 0;
      if (t === 'multi_folder' || t === 'multi_folders') return sim.folderCount >= 2 && sim.fileCount === 0;
      return sim.extensions.some(e => e !== 'folder' && e === t);
    };

    return orBranches.some(br => {
      const parts = [];
      let s = 0, d = 0;
      for (let i = 0; i <= br.length; i++) {
        if (i < br.length) { if (br[i] === '(') d++; else if (br[i] === ')' && d > 0) d--; }
        if (i === br.length || (d === 0 && br[i] === '+')) {
          const p = br.slice(s, i).trim(); s = i + 1; if (p) parts.push(p);
        }
      }
      return parts.every(evalAtom);
    });
  }

  function getChildrenIndices(parentId) {
    const key = (parentId || '').trim().toLowerCase();
    return state.items
      .map((item, idx) => ({ item, idx }))
      .filter(x => (x.item.parent || '').trim().toLowerCase() === key)
      .sort((a, b) => (Number(a.item.order) || 0) - (Number(b.item.order) || 0) || a.idx - b.idx)
      .map(x => x.idx);
  }
  function isDropdown(idx) {
    const it = state.items[idx];
    return isShellClsid(it.command) || (it.type === 'menu' && getChildrenIndices(it.id).length > 0);
  }
  function isDescendant(candidateParentId, itemId) {
    const target = (itemId || '').toLowerCase();
    let cur = (candidateParentId || '').toLowerCase();
    const seen = new Set();
    while (cur && !seen.has(cur)) {
      if (cur === target) return true;
      seen.add(cur);
      const found = state.items.find(x => (x.id || '').toLowerCase() === cur);
      cur = found ? (found.parent || '').toLowerCase() : '';
    }
    return false;
  }
)DECB_UI_JS1") + std::string(R"DECB_UI_JS2(
  // ---- Custom Fluent Context Menu & Browser Menu Blocking ----
  function closeCtxMenu() {
    const m = $('ctxMenu');
    m.classList.remove('open');
    m.innerHTML = '';
  }

  function openItemContextMenu(x, y, idx) {
    closePreviewFlyout();
    const it = state.items[idx];
    if (!it) return;
    const isMenuContainer = it.type === 'menu' || isShellClsid(it.command);
    const sibs = getChildrenIndices(it.parent);
    const pos = sibs.indexOf(idx);

    const actions = [
      { ico: 'E70F', label: 'Edit Item', fn: () => { switchTab('toolbar'); selectItem(idx); } },
      ...(isMenuContainer ? [{ ico: 'E710', label: 'Add Child Button', fn: () => { addNewItem('button', it.id); switchTab('toolbar'); } }] : []),
      { sep: true },
      { ico: 'E70E', label: 'Move Up', disabled: pos <= 0, fn: () => nudgeSibling(idx, -1) },
      { ico: 'E70D', label: 'Move Down', disabled: pos < 0 || pos >= sibs.length - 1, fn: () => nudgeSibling(idx, 1) },
      { ico: 'E8C8', label: 'Duplicate', fn: () => duplicateItem(idx) },
      { sep: true },
      { ico: 'E74D', label: 'Delete', danger: true, fn: () => deleteItem(idx) }
    ];

    const m = $('ctxMenu');
    m.innerHTML = '';
    for (const a of actions) {
      if (a.sep) { m.insertAdjacentHTML('beforeend', '<div class="fly-sep"></div>'); continue; }
      const b = document.createElement('button');
      b.className = 'fly-item' + (a.danger ? ' danger' : '') + (a.disabled ? ' disabled' : '');
      b.innerHTML = `<span class="fluent">&#x${a.ico};</span><span>${esc(a.label)}</span>`;
      b.onclick = () => { closeCtxMenu(); a.fn(); };
      m.appendChild(b);
    }

    m.classList.add('open');
    const mw = m.offsetWidth, mh = m.offsetHeight;
    m.style.left = Math.max(8, Math.min(x, window.innerWidth - mw - 10)) + 'px';
    m.style.top = Math.max(8, Math.min(y, window.innerHeight - mh - 10)) + 'px';
  }

  // Keep text selection highlighted in inputs while clicking custom menu items
  $('ctxMenu').addEventListener('mousedown', e => e.preventDefault());

  async function readHostClipboard() {
    try {
      const res = await api('/api/clipboard');
      if (res && res.ok) return String(res.text || '');
    } catch {}
    try { return await navigator.clipboard.readText(); } catch { return ''; }
  }

  async function writeHostClipboard(text) {
    try {
      const res = await api('/api/clipboard', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ text: String(text ?? '') })
      });
      if (res && res.ok) return true;
    } catch {}
    try { await navigator.clipboard.writeText(String(text ?? '')); return true; } catch { return false; }
  }

  function showCustomMenu(x, y, actions) {
    closePreviewFlyout();
    const m = $('ctxMenu');
    m.innerHTML = '';
    for (const a of actions) {
      if (a.sep) { m.insertAdjacentHTML('beforeend', '<div class="fly-sep"></div>'); continue; }
      const b = document.createElement('button');
      b.type = 'button';
      b.className = 'fly-item' + (a.danger ? ' danger' : '') + (a.disabled ? ' disabled' : '');
      b.innerHTML = `<span class="fluent">&#x${a.ico};</span><span>${esc(a.label)}</span>${a.key ? `<span class="fly-shortcut">${esc(a.key)}</span>` : ''}`;
      b.onclick = () => { closeCtxMenu(); a.fn(); };
      m.appendChild(b);
    }
    m.classList.add('open');
    const mw = m.offsetWidth, mh = m.offsetHeight;
    m.style.left = Math.max(8, Math.min(x, window.innerWidth - mw - 10)) + 'px';
    m.style.top = Math.max(8, Math.min(y, window.innerHeight - mh - 10)) + 'px';
  }

  function openTextContextMenu(x, y, el) {
    const isNumber = (el.tagName === 'INPUT' && el.type === 'number');
    const readOnly = !!(el.readOnly || el.disabled);
    const val = el.value || '';
    const start = isNumber ? 0 : (el.selectionStart ?? 0);
    const end = isNumber ? val.length : (el.selectionEnd ?? 0);
    const selectedText = isNumber ? String(window.getSelection() || '') : val.slice(start, end);
    const hasSel = selectedText.length > 0;

    const triggerUpdate = () => {
      el.dispatchEvent(new Event('input', { bubbles: true }));
      el.dispatchEvent(new Event('change', { bubbles: true }));
    };
    const replaceRange = (text, s, e) => {
      el.focus();
      if (isNumber) {
        el.value = text.trim();
        triggerUpdate();
        return;
      }
      el.setSelectionRange(s, e);
      const before = el.value;
      const inserted = text.length > 0
        ? document.execCommand('insertText', false, text)
        : document.execCommand('delete');
      if (!inserted && el.value === before) {
        el.setRangeText(text, s, e, 'end');
      }
      triggerUpdate();
    };

    showCustomMenu(x, y, [
      { ico: 'E8C6', label: 'Cut', key: 'Ctrl+X', disabled: readOnly || !hasSel, fn: async () => {
        await writeHostClipboard(selectedText);
        if (isNumber) { el.value = ''; triggerUpdate(); }
        else replaceRange('', start, end);
      }},
      { ico: 'E8C8', label: 'Copy', key: 'Ctrl+C', disabled: !hasSel, fn: async () => {
        await writeHostClipboard(selectedText);
      }},
      { ico: 'E77F', label: 'Paste', key: 'Ctrl+V', disabled: readOnly, fn: async () => {
        const clip = await readHostClipboard();
        if (clip) replaceRange(clip, start, end);
      }},
      { sep: true },
      { ico: 'E8B3', label: 'Select All', key: 'Ctrl+A', disabled: !val.length, fn: () => {
        el.focus();
        el.select();
      }},
      { ico: 'E74D', label: 'Clear', danger: true, disabled: readOnly || !val.length, fn: () => {
        replaceRange('', 0, val.length);
      }}
    ]);
  }

  // Block Edge/Chrome's native context menu everywhere and show custom Fluent menus instead
  document.addEventListener('contextmenu', e => {
    e.preventDefault();
    const target = e.target;
    if (target && (target.tagName === 'TEXTAREA' ||
        (target.tagName === 'INPUT' && !['checkbox', 'radio', 'range', 'file', 'button', 'submit'].includes(target.type)))) {
      openTextContextMenu(e.clientX, e.clientY, target);
      return;
    }

    const row = target.closest('[data-item-idx]');
    if (row) {
      const idx = parseInt(row.dataset.itemIdx, 10);
      if (Number.isFinite(idx) && state && state.items[idx]) {
        openItemContextMenu(e.clientX, e.clientY, idx);
        return;
      }
    }

    const pageSel = String(window.getSelection() || '');
    if (pageSel) {
      showCustomMenu(e.clientX, e.clientY, [
        { ico: 'E8C8', label: 'Copy', key: 'Ctrl+C', fn: () => writeHostClipboard(pageSel) }
      ]);
      return;
    }

    closeCtxMenu();
  });

  // ---- Live Command Bar Preview & Anchored Flyout ----
  function closePreviewFlyout() {
    if (openFlyoutEl) { openFlyoutEl.remove(); openFlyoutEl = null; openFlyoutIdx = -1; }
  }
  document.addEventListener('click', e => {
    if (openFlyoutEl && !openFlyoutEl.contains(e.target) && !e.target.closest('.cmd-btn')) closePreviewFlyout();
    if ($('ctxMenu').classList.contains('open') && !$('ctxMenu').contains(e.target)) closeCtxMenu();
  });

  function openPreviewFlyout(anchor, rootIdx, sim) {
    closePreviewFlyout();
    closeCtxMenu();
    if (!anchor || !anchor.isConnected) return;
    const root = state.items[rootIdx];
    const fly = document.createElement('div');
    fly.className = 'preview-flyout';
    let count = 0;

    if (isShellClsid(root.command)) {
      fly.insertAdjacentHTML('beforeend',
        `<div class="fly-item disabled"><span class="fluent">&#xE7B8;</span><span>Native Shell Extension Menu</span><span class="fly-badge">CLSID</span></div>`);
      count++;
    }

    const children = getChildrenIndices(root.id);
    let pendingSep = count > 0 && children.length > 0;
    for (const cIdx of children) {
      const c = state.items[cIdx];
      const ok = matchesFilter(c.matchExtensions, sim);
      if (!ok && !state.disabledInsteadOfHidden) continue;
      if (c.separatorBefore && count > 0) pendingSep = true;
      if (pendingSep && count > 0) {
        fly.insertAdjacentHTML('beforeend', '<div class="fly-sep"></div>');
        pendingSep = false;
      }
      const lbl = clampText(resolvePreviewLabel(c.labelText || c.id, sim), 44);
      const btn = document.createElement('button');
      btn.className = 'fly-item' + (ok ? '' : ' disabled');
      btn.innerHTML = `${renderIconHtml(c, false)}<span>${esc(lbl)}</span>${isDropdown(cIdx) ? '<span class="fluent" style="margin-left:auto;font-size:11px">&#xE76C;</span>' : ''}`;
      btn.onclick = () => { closePreviewFlyout(); selectItem(cIdx); switchTab('toolbar'); };
      fly.appendChild(btn);
      count++;
      if (c.separatorAfter) pendingSep = true;
    }

    if (count === 0) {
      fly.innerHTML = '<div class="fly-item disabled"><span>No actions available</span></div>';
    }

    document.body.appendChild(fly);
    const rect = anchor.getBoundingClientRect();
    const flyW = fly.offsetWidth;
    const flyH = fly.offsetHeight;
    const left = Math.max(8, Math.min(rect.left, window.innerWidth - flyW - 10));
    const top = (rect.bottom + 4 + flyH > window.innerHeight && rect.top - flyH - 4 > 8)
      ? (rect.top - flyH - 4) : (rect.bottom + 4);
    fly.style.left = left + 'px';
    fly.style.top = top + 'px';
    openFlyoutEl = fly;
    openFlyoutIdx = rootIdx;
  }

  function renderPreview() {
    closePreviewFlyout();
    const bar = $('previewBar');
    const sim = SIM_PRESETS[$('simSelect').value] || SIM_PRESETS.none;
    const hide = state.hideDefaultButtons || {};
    const lbls = state.systemButtonLabels || {};

    const leftGroup = document.createElement('div');
    leftGroup.className = 'cmdbar-group';
    const rightGroup = document.createElement('div');
    rightGroup.className = 'cmdbar-group';

    const appendBuiltin = (def, target) => {
      if (hide[def.key]) return false;
      if (def.hideInRecycle && sim.ctx === 'recycle') return false;
      if (def.ctx && def.ctx !== sim.ctx) return false;
      const custom = (lbls[def.key] || '').trim();
      const text = custom || def.defaultLabel;
      const btn = document.createElement('button');
      btn.className = 'cmd-btn';
      btn.title = def.name + ' (Built-in)';
      btn.innerHTML = `<span class="fluent">&#x${def.glyph};</span>${text ? `<span>${esc(text)}</span>` : ''}`;
      btn.onclick = () => switchTab('builtin');
      target.appendChild(btn);
      return true;
    };
    const appendSep = (target, cls = '') => {
      const s = document.createElement('div');
      s.className = 'cmd-sep' + (cls ? ' ' + cls : '');
      target.appendChild(s);
    };

    // Match Windows 11 Explorer order: New | Cut..Delete | Sort, View | Contextual (Img/Arch/Recycle) | ...
    const newShown = appendBuiltin(BUILTIN_DEFS[0], leftGroup);
    if (newShown && !hide.separatorAfterNew) appendSep(leftGroup);

    let editCount = 0;
    for (let i = 1; i <= 6; i++) if (appendBuiltin(BUILTIN_DEFS[i], leftGroup)) editCount++;
    if (editCount > 0 && !hide.separatorAfterDelete) appendSep(leftGroup);

    let viewCount = 0;
    for (let i = 7; i <= 8; i++) if (appendBuiltin(BUILTIN_DEFS[i], leftGroup)) viewCount++;

    // Contextual buttons (Set as background, Rotate, Extract all, Empty Bin, Restore All, Restore Selected)
    const ctxBtns = [];
    for (let i = 9; i <= 15; i++) {
      const def = BUILTIN_DEFS[i];
      if (!hide[def.key] && (!def.ctx || def.ctx === sim.ctx)) ctxBtns.push(def);
    }

    if (viewCount > 0 && (ctxBtns.length > 0 || !hide.separatorAfterView)) {
      if (ctxBtns.length > 0) appendSep(leftGroup);
    }
    for (const def of ctxBtns) appendBuiltin(def, leftGroup);

    if ((ctxBtns.length > 0 || viewCount > 0) && !hide.separatorAfterView) {
      appendSep(leftGroup);
    }

    if (!hide.moreOptions) {
      const m = document.createElement('button');
      m.className = 'cmd-btn'; m.title = 'See more (Built-in)';
      m.innerHTML = '<span class="fluent">&#xE712;</span>';
      m.onclick = () => switchTab('builtin');
      leftGroup.appendChild(m);
    }

    const customTarget = state.placeOnSecondaryBar ? rightGroup : leftGroup;
    const roots = getChildrenIndices('');
    let prevCustomSep = false;
    let addedCustom = 0;

    for (const idx of roots) {
      const it = state.items[idx];
      const ok = matchesFilter(it.matchExtensions, sim);
      if (!ok && !state.disabledInsteadOfHidden) continue;

      if (it.separatorBefore && (addedCustom > 0 || customTarget.children.length > 0) && !prevCustomSep) {
        appendSep(customTarget, 'custom-sep');
        prevCustomSep = true;
      }

      const btn = document.createElement('button');
      btn.dataset.previewIdx = String(idx);
      btn.dataset.itemIdx = String(idx);
      btn.className = 'cmd-btn custom' + (idx === selectedIdx ? ' selected-btn' : '') + (ok ? '' : ' disabled-btn');
      const fullLbl = resolvePreviewLabel(it.labelText || it.id, sim);
      const shortLbl = clampText(fullLbl, 24);
      const dd = isDropdown(idx);
      btn.title = fullLbl + (it.command ? ' — ' + it.command : '');
      btn.innerHTML = `${renderIconHtml(it, true)}${it.showLabel && shortLbl ? `<span>${esc(shortLbl)}</span>` : ''}${dd ? '<span class="cmd-caret">&#x25BE;</span>' : ''}`;
      btn.onclick = ev => {
        ev.stopPropagation();
        const wasOpenHere = (openFlyoutIdx === idx);
        selectItem(idx);
        if (dd && ok && !wasOpenHere) {
          const liveBtn = $('previewBar').querySelector(`[data-preview-idx="${idx}"]`);
          if (liveBtn) openPreviewFlyout(liveBtn, idx, sim);
        }
      };
      customTarget.appendChild(btn);
      addedCustom++;
      prevCustomSep = false;

      if (it.separatorAfter) {
        appendSep(customTarget, 'custom-sep');
        prevCustomSep = true;
      }
    }

    if (prevCustomSep && customTarget.lastElementChild?.classList.contains('custom-sep')) {
      customTarget.lastElementChild.remove();
    }

    if (state.showSettingsButton) {
      const gear = document.createElement('button');
      gear.className = 'cmd-btn custom';
      gear.title = 'Command Bar Settings (Quick Access Gear)';
      gear.innerHTML = '<span class="fluent">&#xE713;</span>';
      gear.onclick = () => switchTab('layout');
      customTarget.appendChild(gear);
    }

    appendBuiltin(BUILTIN_DEFS[16], rightGroup);

    bar.innerHTML = '';
    bar.appendChild(leftGroup);
    bar.appendChild(rightGroup);
  }

  // ---- Tree List, Animated Collapse & Drag-to-Reorder ----
  function reorderSibling(fromIdx, toIdx) {
    if (fromIdx === toIdx || fromIdx < 0 || toIdx < 0) return;
    const pFrom = (state.items[fromIdx].parent || '').trim().toLowerCase();
    const pTo = (state.items[toIdx].parent || '').trim().toLowerCase();
    if (pFrom !== pTo) {
      showToast('Use Parent Menu in the editor to move items across menus', 'warn');
      return;
    }
    const sibs = getChildrenIndices(state.items[fromIdx].parent);
    const oldPos = sibs.indexOf(fromIdx);
    const newPos = sibs.indexOf(toIdx);
    if (oldPos < 0 || newPos < 0) return;
    sibs.splice(oldPos, 1);
    sibs.splice(newPos, 0, fromIdx);
    sibs.forEach((idx, i) => { state.items[idx].order = i + 1; });
    setDirty(true);
    renderAll();
  }

  function nudgeSibling(idx, delta) {
    const sibs = getChildrenIndices(state.items[idx].parent);
    const pos = sibs.indexOf(idx);
    const target = pos + delta;
    if (pos < 0 || target < 0 || target >= sibs.length) return;
    reorderSibling(idx, sibs[target]);
  }

  function duplicateItem(idx) {
    const it = state.items[idx];
    if (!it) return;
    const copy = JSON.parse(JSON.stringify(it));
    let n = 1, cand = it.id + '_copy';
    while (state.items.some(x => x.id.toLowerCase() === cand.toLowerCase())) cand = it.id + '_copy_' + (++n);
    copy.id = cand;
    copy.order = (Number(it.order) || 0) + 0.5;
    state.items.push(copy);
    selectedIdx = state.items.length - 1;
    setDirty(true);
    renderAll();
    showToast('Item duplicated');
  }

  function deleteItem(idx) {
    const it = state.items[idx];
    if (!it) return;
    const removedId = (it.id || '').toLowerCase();
    state.items.splice(idx, 1);
    state.items.forEach(x => { if ((x.parent || '').toLowerCase() === removedId) x.parent = ''; });
    if (selectedIdx === idx) selectedIdx = Math.min(idx, state.items.length - 1);
    else if (selectedIdx > idx) selectedIdx--;
    setDirty(true);
    renderAll();
    showToast('Item deleted');
  }

  function renderTree() {
    $('navItemCount').textContent = state.items.length;
    const list = $('treeList');
    const q = ($('itemSearch').value || '').trim().toLowerCase();
    const isNarrow = window.innerWidth <= 960;
    const dock = $('editorDock');

    // Park EDITOR_CARD safely in #editorDock before rebuilding list so it is never lost from DOM
    if (EDITOR_CARD.parentElement !== dock) dock.appendChild(EDITOR_CARD);

    list.innerHTML = '';
    const visited = new Set();

    const itemSelfMatches = idx => {
      if (!q) return true;
      const it = state.items[idx];
      return (it.id + ' ' + it.labelText + ' ' + it.command + ' ' + it.matchExtensions).toLowerCase().includes(q);
    };
    const matchesSearch = idx => {
      if (itemSelfMatches(idx)) return true;
      return getChildrenIndices(state.items[idx].id).some(matchesSearch);
    };

    const buildNode = (idx, depth, isOrphan = false, parentMatched = false) => {
      if (visited.has(idx) || depth > 8) return null;
      const selfOk = itemSelfMatches(idx);
      if (!parentMatched && !selfOk && !matchesSearch(idx)) return null;
      visited.add(idx);
      const it = state.items[idx];
      const children = getChildrenIndices(it.id);
      const hasKids = children.length > 0;
      const idKey = (it.id || '').toLowerCase();
      const isCollapsed = collapsedIds.has(idKey) && !q;

      const wrap = document.createElement('div');
      wrap.className = 'tree-row-wrap';

      const row = document.createElement('div');
      row.dataset.itemIdx = String(idx);
      row.className = 'tree-row' + (idx === selectedIdx ? ' selected' : '');
      row.style.paddingLeft = (8 + depth * 18) + 'px';
      row.draggable = true;

      row.ondragstart = e => {
        dragIndex = idx;
        row.classList.add('dragging');
        e.dataTransfer.effectAllowed = 'move';
        e.dataTransfer.setData('text/plain', String(idx));
      };
      row.ondragend = () => { dragIndex = -1; row.classList.remove('dragging'); };
      row.ondragover = e => {
        if (dragIndex < 0 || dragIndex === idx) return;
        if ((state.items[dragIndex].parent || '').toLowerCase() === (it.parent || '').toLowerCase()) {
          e.preventDefault();
          row.classList.add('drag-over');
        }
      };
      row.ondragleave = () => row.classList.remove('drag-over');
      row.ondrop = e => {
        e.preventDefault();
        row.classList.remove('drag-over');
        if (dragIndex >= 0 && dragIndex !== idx) reorderSibling(dragIndex, idx);
      };

      const chevHtml = hasKids
        ? `<button class="chev-btn${isCollapsed ? ' collapsed' : ''}" data-chev="${esc(idKey)}" title="Expand / collapse"><span class="fluent" style="font-size:11px">&#xE70D;</span></button>`
        : '<span class="chev-spacer"></span>';

      const tags = [];
      if (isOrphan) tags.push('<span class="tag warn">Orphan</span>');
      if (isShellClsid(it.command)) tags.push('<span class="tag accent">Shell</span>');
      else if (it.type === 'menu') tags.push(`<span class="tag accent">Menu (${children.length})</span>`);
      if (/^(silent|hidden):/i.test(it.command || '')) tags.push('<span class="tag">Silent</span>');
      if ((it.matchExtensions || '').trim()) tags.push('<span class="tag">Filter</span>');

      row.innerHTML = `
        <span class="drag-handle fluent" title="Drag to reorder">&#xE784;</span>
        ${chevHtml}
        <span class="row-ico">${renderIconHtml(it, true)}</span>
        <div class="row-main">
          <div class="row-title">${esc(it.labelText || it.id)}</div>
          <div class="row-sub">${esc(it.id)}${it.command ? ' • ' + esc(it.command) : ''}</div>
        </div>
        <div class="row-tags">${tags.join('')}</div>
        <div class="row-order-btns">
          <button class="btn sm icon-only" data-up="${idx}" title="Move up"><span class="fluent" style="font-size:11px">&#xE70E;</span></button>
          <button class="btn sm icon-only" data-dn="${idx}" title="Move down"><span class="fluent" style="font-size:11px">&#xE70D;</span></button>
        </div>`;

      let kidsWrap = null;
      if (hasKids) {
        kidsWrap = document.createElement('div');
        kidsWrap.className = 'tree-children' + (isCollapsed ? ' collapsed' : '');
        const inner = document.createElement('div');
        inner.className = 'tree-children-inner';
        for (const cIdx of children) {
          const childNode = buildNode(cIdx, depth + 1, false, parentMatched || selfOk);
          if (childNode) inner.appendChild(childNode);
        }
        kidsWrap.appendChild(inner);
      }

      row.onclick = e => {
        const ch = e.target.closest('[data-chev]');
        if (ch && kidsWrap) {
          e.stopPropagation();
          const nowCollapsed = !collapsedIds.has(idKey);
          if (nowCollapsed) collapsedIds.add(idKey); else collapsedIds.delete(idKey);
          ch.classList.toggle('collapsed', nowCollapsed);
          kidsWrap.classList.toggle('collapsed', nowCollapsed);
          return;
        }
        const up = e.target.closest('[data-up]');
        if (up) { e.stopPropagation(); nudgeSibling(idx, -1); return; }
        const dn = e.target.closest('[data-dn]');
        if (dn) { e.stopPropagation(); nudgeSibling(idx, 1); return; }
        selectItem(isNarrow && selectedIdx === idx ? -1 : idx);
      };

      wrap.appendChild(row);
      if (isNarrow && idx === selectedIdx) {
        const slot = document.createElement('div');
        slot.className = 'inline-editor-slot';
        slot.appendChild(EDITOR_CARD);
        wrap.appendChild(slot);
      }
      if (kidsWrap) wrap.appendChild(kidsWrap);
      return wrap;
    };

    getChildrenIndices('').forEach(idx => {
      const node = buildNode(idx, 0, false, false);
      if (node) list.appendChild(node);
    });

    // Only truly orphaned items (missing/cyclic parent) remain unvisited
    state.items.forEach((_, idx) => {
      if (!visited.has(idx) && matchesSearch(idx)) {
        const node = buildNode(idx, 0, true, false);
        if (node) list.appendChild(node);
      }
    });

    if (list.children.length === 0) {
      list.innerHTML = '<div class="empty-state">No toolbar items match. Click <b>+ Button</b> or <b>+ Menu</b> to add one.</div>';
    }

    renderEditor(false);
  }

  function selectItem(idx) {
    const changed = (selectedIdx !== idx);
    selectedIdx = idx;
    if (window.innerWidth <= 960) {
      renderTree();
      renderPreview();
      if (selectedIdx >= 0) {
        requestAnimationFrame(() => {
          const r = $('treeList').querySelector(`[data-item-idx="${selectedIdx}"]`);
          if (r) r.scrollIntoView({ block: 'nearest', behavior: 'smooth' });
        });
      }
      return;
    }
    // Update selection highlights in place on wide screens (keeps scroll & collapse animations smooth)
    $('treeList').querySelectorAll('.tree-row').forEach(r => {
      r.classList.toggle('selected', parseInt(r.dataset.itemIdx, 10) === selectedIdx);
    });
    $('previewBar').querySelectorAll('[data-preview-idx]').forEach(b => {
      b.classList.toggle('selected-btn', parseInt(b.dataset.previewIdx, 10) === selectedIdx);
    });
    renderEditor(changed);
  }
)DECB_UI_JS2") + std::string(R"DECB_UI_JS3(
  // ---- Responsive Item Editor ----
  function renderEditor(animate = false) {
    const card = EDITOR_CARD;
    if (selectedIdx < 0 || selectedIdx >= state.items.length) {
      card.style.display = window.innerWidth <= 960 ? 'none' : 'block';
      card.innerHTML = '<div class="empty-state"><div class="fluent" style="font-size:28px;margin-bottom:8px">&#xE70F;</div><div>Select any button or dropdown menu to edit its properties.</div></div>';
      return;
    }
    card.style.display = 'block';
    if (animate) {
      card.classList.remove('editor-anim');
      void card.offsetWidth;
      card.classList.add('editor-anim');
    }

    const it = state.items[selectedIdx];
    const isSilent = /^(silent|hidden):/i.test(it.command || '');
    const cleanCmd = (it.command || '').replace(/^(silent|hidden):/i, '');

    const parentOptions = ['<option value="">(Top-level Command Bar)</option>'];
    state.items.forEach((cand, cIdx) => {
      if (cIdx === selectedIdx) return;
      if (cand.type !== 'menu' && !isShellClsid(cand.command)) return;
      if (isDescendant(cand.id, it.id)) return;
      const sel = (it.parent || '').toLowerCase() === (cand.id || '').toLowerCase() ? ' selected' : '';
      parentOptions.push(`<option value="${esc(cand.id)}"${sel}>${esc(cand.labelText || cand.id)} (${esc(cand.id)})</option>`);
    });

    card.innerHTML = `
      <div class="panel-head">
        <div style="display:flex;align-items:center;gap:8px">
          <span class="row-ico">${renderIconHtml(it, true)}</span>
          <span class="section-title">Edit: ${esc(it.labelText || it.id)}</span>
        </div>
        <div style="display:flex;gap:6px">
          <button class="btn sm" id="edDup"><span class="fluent">&#xE8C8;</span>Duplicate</button>
          <button class="btn sm danger" id="edDel"><span class="fluent">&#xE74D;</span>Delete</button>
        </div>
      </div>
      <div class="panel-body">
        <div class="form-grid">
          <div class="field">
            <label>Item Type</label>
            <select class="select" id="edType">
              <option value="button"${it.type !== 'menu' ? ' selected' : ''}>Single Button</option>
              <option value="menu"${it.type === 'menu' ? ' selected' : ''}>Dropdown Menu Container</option>
            </select>
          </div>
          <div class="field">
            <label>Item ID (Unique)</label>
            <input class="input" id="edId" value="${esc(it.id)}">
          </div>
          <div class="field">
            <label>Parent Menu</label>
            <select class="select" id="edParent">${parentOptions.join('')}</select>
          </div>
          <div class="field">
            <label>Order / Priority</label>
            <input class="input" id="edOrder" type="number" step="any" value="${esc(it.order ?? 0)}">
          </div>
          <div class="field full">
            <label>
              <span>Command</span>
              <label class="switch-inline" title="Prefix command with silent: to run CLI tools/scripts with zero console flash">
                <span>Silent (no console)</span>
                <span class="switch"><input type="checkbox" id="edSilent"${isSilent ? ' checked' : ''}><span class="slider"></span></span>
              </label>
            </label>
            <div class="input-row">
              <input class="input" id="edCmd" value="${esc(cleanCmd)}" placeholder="pwsh.exe, wt.exe, internal:OpenWith, or shell:clsid:{...}">
              <button class="btn sm" id="edBrowseCmd">Browse...</button>
            </div>
            <div class="chips">
              ${['internal:Settings','internal:OpenWith','internal:FolderOptions','internal:TogglePreview','internal:ToggleDetails']
                .map(c => `<button type="button" class="chip" data-setcmd="${c}">${c}</button>`).join('')}
            </div>
          </div>
          <div class="field full">
            <label>Parameters</label>
            <input class="input" id="edParams" value="${esc(it.parameters)}" placeholder='-NoProfile -File "C:\\script.ps1" %sel%'>
            <div class="chips">
              ${PARAM_TOKENS.map(t => `<button type="button" class="chip" data-ins="edParams" data-val="${esc(t)}">${esc(t)}</button>`).join('')}
            </div>
          </div>
          <div class="field full">
            <label><span>File Extension Filter (matchExtensions)</span><span class="hint">Click chips to toggle</span></label>
            <input class="input" id="edFilter" value="${esc(it.matchExtensions)}" placeholder="Leave blank or * to always show (e.g. single_file, rar, zip, -exe)">
            <div class="chips" id="filterChipsWrap">
              ${FILTER_CHIPS.map(f => `<button type="button" class="chip" data-togglefilter="${esc(f)}">${esc(f)}</button>`).join('')}
            </div>
          </div>
          <div class="field">
            <label>Custom Label Text</label>
            <input class="input" id="edLabel" value="${esc(it.labelText)}" placeholder="Supports %base%, %c%, %d_name%...">
          </div>
          <div class="field">
            <label>Icon (Glyph hex, Path, or Light | Dark)</label>
            <div class="input-row">
              <input class="input" id="edIcon" value="${esc(it.iconGlyph)}" placeholder="E713, winrar.exe, or C:\\icon.png">
              <button class="btn sm" id="edPickGlyph" title="Browse Fluent Icons"><span class="fluent">&#xE790;</span></button>
              <button class="btn sm" id="edBrowseIcon" title="Browse icon file">...</button>
            </div>
          </div>
          <div class="field full">
            <div class="toggles-grid">
              <div class="toggle-row" style="margin:0"><div class="toggle-title">Show Label</div><label class="switch"><input type="checkbox" id="edShowLabel"${it.showLabel ? ' checked' : ''}><span class="slider"></span></label></div>
              <div class="toggle-row" style="margin:0"><div class="toggle-title">Hide Icon</div><label class="switch"><input type="checkbox" id="edHideIcon"${it.hideIcon ? ' checked' : ''}><span class="slider"></span></label></div>
              <div class="toggle-row" style="margin:0"><div class="toggle-title">Separator Before</div><label class="switch"><input type="checkbox" id="edSepBefore"${it.separatorBefore ? ' checked' : ''}><span class="slider"></span></label></div>
              <div class="toggle-row" style="margin:0"><div class="toggle-title">Separator After</div><label class="switch"><input type="checkbox" id="edSepAfter"${it.separatorAfter ? ' checked' : ''}><span class="slider"></span></label></div>
            </div>
          </div>
        </div>
      </div>`;

    const syncFilterChips = () => {
      const activeSet = new Set(splitFilterTokens($('edFilter').value).map(normFilterTok));
      card.querySelectorAll('[data-togglefilter]').forEach(b => {
        b.classList.toggle('active', activeSet.has(normFilterTok(b.dataset.togglefilter)));
      });
    };
    syncFilterChips();

    const syncCmd = () => {
      const base = $('edCmd').value.trim().replace(/^(silent|hidden):/i, '');
      it.command = ($('edSilent').checked && base && !isInternalCmd(base) && !isShellClsid(base))
        ? ('silent:' + base) : base;
      setDirty(true);
      renderPreview();
      renderTreeKeepFocus();
    };

    $('edType').onchange = () => { it.type = $('edType').value; setDirty(true); renderAll(); };
    $('edId').oninput = () => {
      const oldId = it.id;
      const newId = $('edId').value.trim();
      it.id = newId;
      if (oldId && newId && oldId.toLowerCase() !== newId.toLowerCase()) {
        state.items.forEach(x => { if ((x.parent || '').toLowerCase() === oldId.toLowerCase()) x.parent = newId; });
      }
      setDirty(true); renderPreview();
    };
    $('edId').onchange = () => renderTree();
    $('edParent').onchange = () => { it.parent = $('edParent').value; setDirty(true); renderAll(); };
    $('edOrder').onchange = () => { it.order = parseFloat($('edOrder').value) || 0; setDirty(true); renderAll(); };
    $('edCmd').oninput = syncCmd;
    $('edSilent').onchange = syncCmd;
    $('edParams').oninput = () => { it.parameters = $('edParams').value; setDirty(true); renderPreview(); };
    $('edFilter').oninput = () => {
      it.matchExtensions = $('edFilter').value;
      syncFilterChips();
      setDirty(true); renderPreview();
    };
    $('edLabel').oninput = () => { it.labelText = $('edLabel').value; setDirty(true); renderPreview(); };
    $('edLabel').onchange = () => renderTree();
    $('edIcon').oninput = () => { it.iconGlyph = $('edIcon').value; setDirty(true); renderPreview(); };
    $('edIcon').onchange = () => renderTree();
    $('edShowLabel').onchange = () => { it.showLabel = $('edShowLabel').checked; setDirty(true); renderPreview(); };
    $('edHideIcon').onchange = () => { it.hideIcon = $('edHideIcon').checked; setDirty(true); renderPreview(); };
    $('edSepBefore').onchange = () => { it.separatorBefore = $('edSepBefore').checked; setDirty(true); renderPreview(); };
    $('edSepAfter').onchange = () => { it.separatorAfter = $('edSepAfter').checked; setDirty(true); renderPreview(); };

    card.querySelectorAll('[data-setcmd]').forEach(b => b.onclick = () => {
      $('edSilent').checked = false;
      $('edCmd').value = b.dataset.setcmd;
      syncCmd();
      renderTree();
    });
    card.querySelectorAll('[data-ins]').forEach(b => b.onclick = () => {
      const inp = $(b.dataset.ins);
      const val = b.dataset.val;
      const start = inp.selectionStart ?? inp.value.length;
      const end = inp.selectionEnd ?? inp.value.length;
      const sep = (start > 0 && inp.value[start - 1] !== ' ' && inp.value[start - 1] !== '"') ? ' ' : '';
      inp.value = inp.value.slice(0, start) + sep + val + inp.value.slice(end);
      inp.dispatchEvent(new Event('input'));
      inp.focus();
    });
    card.querySelectorAll('[data-togglefilter]').forEach(b => b.onclick = () => {
      const tok = b.dataset.togglefilter;
      const targetNorm = normFilterTok(tok);
      const tokens = splitFilterTokens($('edFilter').value);
      const exists = tokens.some(t => normFilterTok(t) === targetNorm);
      const next = exists ? tokens.filter(t => normFilterTok(t) !== targetNorm) : [...tokens, tok];
      $('edFilter').value = next.join(', ');
      $('edFilter').dispatchEvent(new Event('input'));
    });

    $('edBrowseCmd').onclick = async () => {
      try {
        const res = await api('/api/browse?mode=cmd', { method: 'POST' });
        if (res && res.ok && res.path) { $('edCmd').value = res.path; syncCmd(); renderTree(); }
      } catch (e) { showToast('Browse failed: ' + e.message, 'err'); }
    };
    $('edBrowseIcon').onclick = async () => {
      try {
        const res = await api('/api/browse?mode=icon', { method: 'POST' });
        if (res && res.ok && res.path) {
          $('edIcon').value = res.path; it.iconGlyph = res.path; setDirty(true); renderAll();
        }
      } catch (e) { showToast('Browse failed: ' + e.message, 'err'); }
    };
    $('edPickGlyph').onclick = () => openGlyphPicker();
    $('edDup').onclick = () => duplicateItem(selectedIdx);
    $('edDel').onclick = () => deleteItem(selectedIdx);
  }

  function renderTreeKeepFocus() {
    const activeId = document.activeElement?.id;
    const selStart = document.activeElement?.selectionStart;
    renderTree();
    if (activeId && $(activeId)) {
      const el = $(activeId);
      el.focus();
      if (typeof selStart === 'number' && el.setSelectionRange) el.setSelectionRange(selStart, selStart);
    }
  }

  // ---- Glyph Picker ----
  function openGlyphPicker() {
    $('glyphSearch').value = '';
    renderGlyphGrid('');
    $('glyphModal').classList.add('open');
    $('glyphSearch').focus();
  }
  function renderGlyphGrid(q) {
    const query = (q || '').trim().toLowerCase();
    const grid = $('glyphGrid');
    grid.innerHTML = FLUENT_GLYPHS
      .filter(([hex, name]) => !query || hex.toLowerCase().includes(query) || name.toLowerCase().includes(query))
      .map(([hex, name]) => `<button type="button" class="glyph-cell" data-hex="${hex}"><span class="fluent">&#x${hex};</span><span>${esc(name)}</span><span>${hex}</span></button>`)
      .join('');
    grid.querySelectorAll('.glyph-cell').forEach(c => c.onclick = () => {
      if (selectedIdx >= 0 && state.items[selectedIdx]) {
        state.items[selectedIdx].iconGlyph = c.dataset.hex;
        setDirty(true);
        $('glyphModal').classList.remove('open');
        renderAll();
      }
    });
  }
  $('glyphSearch').oninput = e => renderGlyphGrid(e.target.value);
  $('btnCloseGlyph').onclick = () => $('glyphModal').classList.remove('open');
  $('glyphModal').onclick = e => { if (e.target === $('glyphModal')) $('glyphModal').classList.remove('open'); };

  // ---- Built-in Buttons & Layout Tabs ----
  function renderBuiltins() {
    const grid = $('builtinGrid');
    grid.innerHTML = BUILTIN_DEFS.map(def => {
      const hidden = !!(state.hideDefaultButtons && state.hideDefaultButtons[def.key]);
      const lbl = (state.systemButtonLabels && state.systemButtonLabels[def.key]) || '';
      return `<div class="builtin-card">
        <span class="fluent">&#x${def.glyph};</span>
        <div class="builtin-name">${esc(def.name)}</div>
        <input class="input" data-blbl="${def.key}" value="${esc(lbl)}" placeholder="${esc(def.defaultLabel || 'Custom label')}" style="flex:1;min-width:90px">
        <span class="hide-wrap"><span>Hide</span><label class="switch" title="Hide ${esc(def.name)}"><input type="checkbox" data-bhide="${def.key}"${hidden ? ' checked' : ''}><span class="slider"></span></label></span>
      </div>`;
    }).join('');

    grid.querySelectorAll('[data-bhide]').forEach(cb => cb.onchange = () => {
      state.hideDefaultButtons[cb.dataset.bhide] = cb.checked;
      setDirty(true); renderPreview();
    });
    grid.querySelectorAll('[data-blbl]').forEach(inp => inp.oninput = () => {
      state.systemButtonLabels[inp.dataset.blbl] = inp.value;
      setDirty(true); renderPreview();
    });

    const ex = $('builtinExtras');
    ex.innerHTML = EXTRA_HIDES.map(e => `
      <div class="toggle-row">
        <div class="toggle-info"><div class="toggle-title">${esc(e.name)}</div><div class="toggle-desc">${esc(e.desc)}</div></div>
        <label class="switch"><input type="checkbox" data-ehide="${e.key}"${state.hideDefaultButtons[e.key] ? ' checked' : ''}><span class="slider"></span></label>
      </div>`).join('');
    ex.querySelectorAll('[data-ehide]').forEach(cb => cb.onchange = () => {
      state.hideDefaultButtons[cb.dataset.ehide] = cb.checked;
      setDirty(true); renderPreview();
    });
  }

  function renderLayout() {
    const mh = state.menuHover || { openOnHover: false, delay: 400 };
    $('layoutBody').innerHTML = `
      <div class="toggle-row">
        <div class="toggle-info"><div class="toggle-title">Place custom buttons on the right side</div><div class="toggle-desc">Dock items on the secondary command bar next to Details/Preview toggles instead of the main left bar.</div></div>
        <label class="switch"><input type="checkbox" id="optSecondary"${state.placeOnSecondaryBar ? ' checked' : ''}><span class="slider"></span></label>
      </div>
      <div class="toggle-row">
        <div class="toggle-info"><div class="toggle-title">Show quick-access Settings button on toolbar</div><div class="toggle-desc">Places a compact gear button at the end of your custom items. You can still use internal:Settings in any menu when disabled.</div></div>
        <label class="switch"><input type="checkbox" id="optGear"${state.showSettingsButton ? ' checked' : ''}><span class="slider"></span></label>
      </div>
      <div class="toggle-row">
        <div class="toggle-info"><div class="toggle-title">Disable buttons instead of hiding them</div><div class="toggle-desc">Gray out items that don't match the current selection filter instead of collapsing them.</div></div>
        <label class="switch"><input type="checkbox" id="optDisable"${state.disabledInsteadOfHidden ? ' checked' : ''}><span class="slider"></span></label>
      </div>
      <div class="toggle-row">
        <div class="toggle-info"><div class="toggle-title">Open dropdown menus on hover</div><div class="toggle-desc">Expand custom and shell:clsid flyout menus automatically when resting the pointer over them.</div></div>
        <label class="switch"><input type="checkbox" id="optHover"${mh.openOnHover ? ' checked' : ''}><span class="slider"></span></label>
      </div>
      <div class="toggle-row">
        <div class="toggle-info"><div class="toggle-title">Hover open delay</div><div class="toggle-desc">Milliseconds to wait before opening a menu on hover (0 – 5000 ms).</div></div>
        <div class="numbox${mh.openOnHover ? '' : ' is-disabled'}" id="hoverDelayBox">
          <button type="button" class="numbox-btn fluent" id="btnDelayDec" title="Decrease by 50 ms">&#xE738;</button>
          <input type="number" class="numbox-input" id="optHoverDelay" min="0" max="5000" step="50" value="${mh.delay}">
          <span class="numbox-unit">ms</span>
          <button type="button" class="numbox-btn fluent" id="btnDelayInc" title="Increase by 50 ms">&#xE710;</button>
        </div>
      </div>`;

    const setDelay = val => {
      const clamped = Math.max(0, Math.min(5000, Math.round(Number(val) || 0)));
      state.menuHover.delay = clamped;
      $('optHoverDelay').value = clamped;
      setDirty(true);
    };
    $('optSecondary').onchange = e => { state.placeOnSecondaryBar = e.target.checked; setDirty(true); renderPreview(); };
    $('optGear').onchange = e => { state.showSettingsButton = e.target.checked; setDirty(true); renderPreview(); };
    $('optDisable').onchange = e => { state.disabledInsteadOfHidden = e.target.checked; setDirty(true); renderPreview(); };
    $('optHover').onchange = e => {
      state.menuHover.openOnHover = e.target.checked;
      $('hoverDelayBox').classList.toggle('is-disabled', !e.target.checked);
      setDirty(true);
    };
    $('btnDelayDec').onclick = () => setDelay((state.menuHover.delay || 0) - 50);
    $('btnDelayInc').onclick = () => setDelay((state.menuHover.delay || 0) + 50);
    $('optHoverDelay').onchange = e => setDelay(e.target.value);
    $('optHoverDelay').oninput = e => {
      const n = parseInt(e.target.value, 10);
      if (Number.isFinite(n)) { state.menuHover.delay = n; setDirty(true); }
    };
  }

  // ---- Shell Extensions Tab ----
  async function loadShellExtensions(force = false) {
    if (installedExts && !force) { renderShellExts(); return; }
    $('extList').innerHTML = '<div class="empty-state">Scanning Windows Registry for shell extensions...</div>';
    try {
      const data = await api('/api/shell-extensions');
      installedExts = data.extensions || [];
      renderShellExts();
    } catch (e) {
      $('extList').innerHTML = `<div class="empty-state">Failed to scan: ${esc(e.message)}</div>`;
    }
  }
  function renderShellExts() {
    const q = ($('extSearch').value || '').trim().toLowerCase();
    const filtered = (installedExts || []).filter(e =>
      !q || (e.name + ' ' + e.clsid + ' ' + e.module + ' ' + e.kind).toLowerCase().includes(q)
    );
    if (!filtered.length) {
      $('extList').innerHTML = '<div class="empty-state">No matching shell extensions found.</div>';
      return;
    }
    $('extList').innerHTML = filtered.map((ext, i) => `
      <div class="ext-card">
        <div class="ext-meta">
          <div class="ext-title"><span>${esc(ext.name)}</span><span class="tag accent">${esc(ext.kind)}</span>${ext.scopes ? `<span class="tag">${esc(ext.scopes)}</span>` : ''}</div>
          <div class="ext-guid">${esc(ext.command)}</div>
          <div class="hint">${esc(ext.module)}</div>
        </div>
        <button class="btn sm primary" data-addext="${i}"><span class="fluent">&#xE710;</span>Add as Dropdown</button>
      </div>`).join('');
    $('extList').querySelectorAll('[data-addext]').forEach(b => b.onclick = () => {
      const ext = filtered[parseInt(b.dataset.addext, 10)];
      const base = (ext.name.toLowerCase().replace(/[^a-z0-9]+/g, '_').replace(/^_|_$/g, '') || 'shell_ext') + '_menu';
      let id = base, n = 1;
      while (state.items.some(x => x.id.toLowerCase() === id)) id = base + '_' + (++n);
      state.items.push({
        type: 'menu', id, parent: '', order: state.items.length + 1,
        command: ext.command, parameters: '', matchExtensions: 'selected',
        iconGlyph: ext.module || '', hideIcon: false, showLabel: true,
        labelText: ext.name, separatorBefore: false, separatorAfter: false
      });
      selectedIdx = state.items.length - 1;
      setDirty(true);
      switchTab('toolbar');
      renderAll();
      showToast(`Added "${ext.name}" dropdown`);
    });
  }
  $('extSearch').oninput = () => renderShellExts();
  $('btnScanExt').onclick = () => loadShellExtensions(true);

  // ---- Pre-Save Validation ----
  function validateConfig(cfg) {
    const errors = [];
    const seenIds = new Map();
    const guidRe = /^(?:shell:)?clsid:\s*"?\{?[0-9a-fA-F]{8}-[0-9a-fA-F]{4}-[0-9a-fA-F]{4}-[0-9a-fA-F]{4}-[0-9a-fA-F]{12}\}?"?$/i;

    if (!Number.isFinite(cfg.menuHover?.delay) || cfg.menuHover.delay < 0 || cfg.menuHover.delay > 5000) {
      errors.push({ msg: 'Hover open delay must be between 0 and 5000 ms.', tab: 'layout', field: 'optHoverDelay' });
    }

    cfg.items.forEach((it, idx) => {
      const label = it.labelText || it.id || ('Item #' + (idx + 1));
      const trimmedId = (it.id || '').trim();
      if (!trimmedId) {
        errors.push({ msg: `${label}: Item ID cannot be empty.`, tab: 'toolbar', idx, field: 'edId' });
      } else {
        const key = trimmedId.toLowerCase();
        if (seenIds.has(key)) errors.push({ msg: `${label}: Duplicate Item ID "${trimmedId}".`, tab: 'toolbar', idx, field: 'edId' });
        else seenIds.set(key, idx);
      }

      const cmd = (it.command || '').trim();
      if (isInternalCmd(cmd)) {
        const action = cmd.replace(/^(internal|int):/i, '').trim().toLowerCase();
        if (!KNOWN_INTERNALS.has(action)) {
          errors.push({ msg: `${label}: Unknown internal command "${cmd}".`, tab: 'toolbar', idx, field: 'edCmd' });
        }
      } else if (isShellClsid(cmd) && !guidRe.test(cmd)) {
        errors.push({ msg: `${label}: Invalid shell CLSID format "${cmd}".`, tab: 'toolbar', idx, field: 'edCmd' });
      }

      let depth = 0;
      const flt = it.matchExtensions || '';
      for (const ch of flt) {
        if (ch === '(') depth++;
        else if (ch === ')') { depth--; if (depth < 0) break; }
      }
      if (depth !== 0) {
        errors.push({ msg: `${label}: Unbalanced parentheses in extension filter.`, tab: 'toolbar', idx, field: 'edFilter' });
      } else if (/only\(\s*\)/i.test(flt)) {
        errors.push({ msg: `${label}: Empty only() filter requires at least one extension.`, tab: 'toolbar', idx, field: 'edFilter' });
      }
    });

    cfg.items.forEach((it, idx) => {
      const p = (it.parent || '').trim();
      if (!p) return;
      const label = it.labelText || it.id || ('Item #' + (idx + 1));
      const pIdx = seenIds.get(p.toLowerCase());
      if (pIdx === undefined) {
        errors.push({ msg: `${label}: Parent menu "${p}" does not exist.`, tab: 'toolbar', idx, field: 'edParent' });
      } else {
        const pItem = cfg.items[pIdx];
        if (pItem.type !== 'menu' && !isShellClsid(pItem.command)) {
          errors.push({ msg: `${label}: Parent "${p}" is not a dropdown menu.`, tab: 'toolbar', idx, field: 'edParent' });
        } else if (isDescendant(p, it.id)) {
          errors.push({ msg: `${label}: Cyclic parent menu chain detected.`, tab: 'toolbar', idx, field: 'edParent' });
        }
      }
    });

    return errors;
  }

  function showValidationErrors(errors) {
    const banner = $('valBanner');
    if (!errors.length) { banner.classList.remove('show'); return; }
    $('valList').innerHTML = errors.map((e, i) => `
      <li class="val-item">
        <span>• ${esc(e.msg)}</span>
        <button type="button" class="btn sm" data-valjump="${i}">Fix</button>
      </li>`).join('');
    $('valList').querySelectorAll('[data-valjump]').forEach(b => b.onclick = () => {
      const err = errors[parseInt(b.dataset.valjump, 10)];
      switchTab(err.tab || 'toolbar');
      if (typeof err.idx === 'number') selectItem(err.idx);
      setTimeout(() => {
        const el = err.field && $(err.field);
        if (el) {
          el.focus();
          el.classList.add('invalid');
          setTimeout(() => el.classList.remove('invalid'), 2400);
        }
      }, 30);
    });
    banner.classList.add('show');
    document.querySelector('.content').scrollTo({ top: 0, behavior: 'smooth' });
  }
  $('btnCloseVal').onclick = () => $('valBanner').classList.remove('show');

  // ---- Import & Export (JSON + Windhawk YAML) ----
  function yamlQuote(s) {
    const str = String(s ?? '');
    if (str === '') return "''";
    if (/[\x00-\x1f\x7f]/.test(str)) return JSON.stringify(str);
    // Require a leading letter or underscore so numbers, floats, dates, and flags stay strings
    if (/^[A-Za-z_][A-Za-z0-9_.-]*$/.test(str) &&
        !/^(true|false|null|yes|no|on|off|y|n|nan|inf)$/i.test(str)) {
      return str;
    }
    return "'" + str.replace(/'/g, "''") + "'";
  }
  function generateWindhawkYaml() {
    const lines = [
      `configSource: auto`,
      `showSettingsButton: ${state.showSettingsButton ? 1 : 0}`,
      `placeOnSecondaryBar: ${state.placeOnSecondaryBar ? 1 : 0}`,
      `disabledInsteadOfHidden: ${state.disabledInsteadOfHidden ? 1 : 0}`
    ];
    if (!state.items.length) {
      lines.push('items: []');
    } else {
      lines.push('items:');
      for (const it of state.items) {
        const orderStr = (it.order !== undefined && it.order !== null && it.order !== '' && Number(it.order) !== 0)
          ? String(it.order) : '';
        lines.push(`  - type: ${it.type === 'menu' ? 'menu' : 'button'}`);
        lines.push(`    id: ${yamlQuote(it.id)}`);
        lines.push(`    parent: ${yamlQuote(it.parent)}`);
        lines.push(`    order: ${yamlQuote(orderStr)}`);
        lines.push(`    command: ${yamlQuote(it.command)}`);
        lines.push(`    parameters: ${yamlQuote(it.parameters)}`);
        lines.push(`    matchExtensions: ${yamlQuote(it.matchExtensions)}`);
        lines.push(`    iconGlyph: ${yamlQuote(it.iconGlyph)}`);
        lines.push(`    hideIcon: ${it.hideIcon ? 1 : 0}`);
        lines.push(`    showLabel: ${it.showLabel ? 1 : 0}`);
        lines.push(`    labelText: ${yamlQuote(it.labelText)}`);
        lines.push(`    separatorBefore: ${it.separatorBefore ? 1 : 0}`);
        lines.push(`    separatorAfter: ${it.separatorAfter ? 1 : 0}`);
      }
    }

    const hideEntries = Object.entries(state.hideDefaultButtons || {});
    if (!hideEntries.length) {
      lines.push('hideDefaultButtons: {}');
    } else {
      lines.push('hideDefaultButtons:');
      for (const [k, v] of hideEntries) lines.push(`  ${k}: ${v ? 1 : 0}`);
    }

    const labelEntries = Object.entries(state.systemButtonLabels || {}).filter(([, v]) => Boolean(v));
    if (!labelEntries.length) {
      lines.push('systemButtonLabels: {}');
    } else {
      lines.push('systemButtonLabels:');
      for (const [k, v] of labelEntries) lines.push(`  ${k}: ${yamlQuote(v)}`);
    }

    const hoverDelay = Math.max(0, Math.min(5000, Math.round(Number(state.menuHover?.delay ?? 400)) || 0));
    lines.push('menuHover:');
    lines.push(`  openOnHover: ${state.menuHover?.openOnHover ? 1 : 0}`);
    lines.push(`  delay: ${hoverDelay}`);
    return lines.join('\n') + '\n';
  }
  function renderBackupTab() {
    $('configPathHint').innerHTML = `Config file: <code>${esc(meta.configPath || '%LOCALAPPDATA%\\DynamicExplorerCommandBar\\config.json')}</code> • Active source: <b>${meta.loadedFromJson ? 'GUI config.json' : 'Windhawk Settings'}</b>`;
    $('yamlExportArea').value = generateWindhawkYaml();
  }
  function cleanPayloadForSave() {
    const copy = JSON.parse(JSON.stringify(state));
    delete copy._meta;
    return copy;
  }

  $('btnExportJson').onclick = () => {
    const blob = new Blob([JSON.stringify(cleanPayloadForSave(), null, 2) + '\n'], { type: 'application/json' });
    const a = document.createElement('a');
    a.href = URL.createObjectURL(blob); a.download = 'dynamic-explorer-command-bar-config.json'; a.click();
    URL.revokeObjectURL(a.href);
    showToast('Downloaded config JSON');
  };
  $('btnImportJsonFile').onclick = () => $('jsonFileInput').click();
  $('jsonFileInput').onchange = async e => {
    const f = e.target.files?.[0];
    if (!f) return;
    try { applyImportedJson(await f.text()); }
    catch (err) { showToast('Invalid JSON file: ' + err.message, 'err'); }
    e.target.value = '';
  };
  $('btnApplyPastedJson').onclick = () => {
    try { applyImportedJson($('pasteJsonArea').value); }
    catch (err) { showToast('Invalid JSON: ' + err.message, 'err'); }
  };
  function applyImportedJson(text) {
    const parsed = JSON.parse(text);
    if (!parsed || typeof parsed !== 'object' || !Array.isArray(parsed.items)) throw new Error('Missing items array');
    state = normalizeConfig(parsed);
    selectedIdx = state.items.length ? 0 : -1;
    setDirty(true);
    renderAll();
    showToast('Imported JSON — click Save & Apply to write to Explorer', 'warn');
  }
  $('btnCopyYaml').onclick = async () => {
    try { await navigator.clipboard.writeText($('yamlExportArea').value); showToast('Copied Windhawk YAML'); }
    catch { $('yamlExportArea').select(); document.execCommand('copy'); showToast('Copied Windhawk YAML'); }
  };
  $('btnDownloadYaml').onclick = () => {
    const blob = new Blob([$('yamlExportArea').value], { type: 'text/yaml' });
    const a = document.createElement('a');
    a.href = URL.createObjectURL(blob); a.download = 'dynamic-explorer-command-bar.yaml'; a.click();
    URL.revokeObjectURL(a.href);
  };
  $('btnImportWindhawk').onclick = async () => {
    try {
      const res = await api('/api/import-windhawk', { method: 'POST' });
      if (res?.config) {
        meta = res.config._meta || meta;
        state = normalizeConfig(res.config);
        selectedIdx = state.items.length ? 0 : -1;
        setDirty(true);
        renderAll();
        showToast('Loaded Windhawk settings — click Save & Apply to save as config.json', 'warn');
      }
    } catch (e) { showToast('Import failed: ' + e.message, 'err'); }
  };
  $('btnResetDefaults').onclick = async () => {
    if (!confirm('Delete config.json and fall back to Windhawk settings?')) return;
    try {
      const res = await api('/api/reset-defaults', { method: 'POST' });
      if (res?.config) {
        meta = res.config._meta || {};
        state = normalizeConfig(res.config);
        selectedIdx = state.items.length ? 0 : -1;
        setDirty(false);
        showValidationErrors([]);
        renderAll();
        showToast('Reset complete & Explorer refreshed');
      }
    } catch (e) { showToast('Reset failed: ' + e.message, 'err'); }
  };

  // ---- Navigation, Add, Save, Heartbeat & Shortcuts ----
  function renderAboutTab() {
    $('aboutVer').textContent = 'v' + (meta.modVersion || '1.2.0');
    const cfgPath = meta.configPath || '%LOCALAPPDATA%\\DynamicExplorerCommandBar\\config.json';
    $('aboutEnvBody').innerHTML = `
      <div class="about-kv"><span class="about-k">Active Source</span><span class="about-v">${meta.loadedFromJson ? 'GUI config.json' : 'Windhawk Settings'}</span></div>
      <div class="about-kv"><span class="about-k">Config File</span><span class="about-v"><code>${esc(cfgPath)}</code></span></div>
      <div class="about-kv"><span class="about-k">Configured Items</span><span class="about-v">${state.items.length}</span></div>
      <div class="about-kv"><span class="about-k">Loopback Endpoint</span><span class="about-v">127.0.0.1:${esc(location.port)} (on-demand)</span></div>`;
  }
  $('btnCopyCfgPath').onclick = async () => {
    const p = meta.configPath || '%LOCALAPPDATA%\\DynamicExplorerCommandBar\\config.json';
    try { await navigator.clipboard.writeText(p); showToast('Copied config.json path'); }
    catch { showToast(p, 'warn'); }
  };

  function switchTab(name) {
    closeCtxMenu();
    closePreviewFlyout();
    document.querySelectorAll('.nav-btn').forEach(b => b.classList.toggle('active', b.dataset.tab === name));
    document.querySelectorAll('.tab-pane').forEach(p => p.classList.toggle('active', p.id === 'tab-' + name));
    if (name === 'shellext') loadShellExtensions(false);
    if (name === 'backup') renderBackupTab();
    if (name === 'about') renderAboutTab();
  }
  $('sidebarNav').querySelectorAll('.nav-btn').forEach(b => b.onclick = () => switchTab(b.dataset.tab));

  function addNewItem(type, explicitParent = null) {
    const baseId = type === 'menu' ? 'new_menu' : 'new_button';
    let id = baseId, n = 1;
    while (state.items.some(x => x.id.toLowerCase() === id)) id = baseId + '_' + (++n);
    const parent = explicitParent !== null
      ? explicitParent
      : ((selectedIdx >= 0 && state.items[selectedIdx] && (state.items[selectedIdx].type === 'menu' || isShellClsid(state.items[selectedIdx].command)))
        ? state.items[selectedIdx].id : '');
    state.items.push({
      type, id, parent, order: getChildrenIndices(parent).length + 1,
      command: type === 'menu' ? '' : 'wt.exe', parameters: '', matchExtensions: '',
      iconGlyph: type === 'menu' ? 'E70D' : 'E756', hideIcon: false, showLabel: true,
      labelText: type === 'menu' ? 'New Menu' : 'New Button',
      separatorBefore: false, separatorAfter: false
    });
    if (parent) collapsedIds.delete(parent.toLowerCase());
    selectedIdx = state.items.length - 1;
    setDirty(true);
    renderAll();
  }
  $('btnAddButton').onclick = () => addNewItem('button');
  $('btnAddMenu').onclick = () => addNewItem('menu');
  $('itemSearch').oninput = () => renderTree();
  $('simSelect').onchange = () => renderPreview();

  function applyTheme(dark) {
    document.documentElement.dataset.theme = dark ? 'dark' : 'light';
    $('themeLabel').textContent = dark ? 'Dark' : 'Light';
  }
  $('btnThemeToggle').onclick = () => {
    applyTheme(document.documentElement.dataset.theme !== 'dark');
    renderAll();
  };

  async function saveConfig() {
    if (!dirty || disconnected) return;
    const errors = validateConfig(state);
    showValidationErrors(errors);
    if (errors.length) {
      showToast(`Cannot save: ${errors.length} validation issue${errors.length > 1 ? 's' : ''} found`, 'err');
      return;
    }
    try {
      const res = await api('/api/config', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify(cleanPayloadForSave())
      });
      if (res && res.ok) {
        meta = res.config?._meta || meta;
        setDirty(false);
        showValidationErrors([]);
        updateSubtitle();
        if ($('tab-backup').classList.contains('active')) renderBackupTab();
        if (res.applied === false) {
          showToast(res.warning || 'Saved config.json (switch Configuration source to Auto in Windhawk to apply)', 'warn');
        } else {
          showToast('Saved config.json & refreshed all File Explorer windows');
        }
      } else {
        showToast(res?.error || 'Save failed', 'err');
      }
    } catch (e) {
      if (e.message.includes('Failed to fetch')) setDisconnected(true);
      showToast('Save failed: ' + e.message, 'err');
    }
  }
  $('btnSave').onclick = saveConfig;
  $('btnReload').onclick = () => loadInitial();

  // Route app shortcuts cleanly and suppress distracting browser shortcuts (Print / View Source)
  window.addEventListener('keydown', e => {
    if (e.key === 'Escape') {
      closeCtxMenu();
      closePreviewFlyout();
      $('glyphModal').classList.remove('open');
      return;
    }
    if (e.ctrlKey || e.metaKey) {
      const k = e.key.toLowerCase();
      if (k === 's') { e.preventDefault(); saveConfig(); }
      else if (k === 'p' || k === 'u') { e.preventDefault(); }
      else if (k === 'r') { e.preventDefault(); loadInitial(); }
    } else if (e.key === 'F5') {
      e.preventDefault();
      loadInitial();
    }
  });

  let lastNarrow = window.innerWidth <= 960;
  window.addEventListener('resize', () => {
    closeCtxMenu();
    closePreviewFlyout();
    const nowNarrow = window.innerWidth <= 960;
    if (nowNarrow !== lastNarrow && state) {
      lastNarrow = nowNarrow;
      if (!nowNarrow && selectedIdx < 0 && state.items.length > 0) selectedIdx = 0;
      renderTree();
    }
  });

  function normalizeConfig(raw) {
    return {
      schemaVersion: 1,
      showSettingsButton: raw.showSettingsButton !== false,
      placeOnSecondaryBar: raw.placeOnSecondaryBar !== false,
      disabledInsteadOfHidden: !!raw.disabledInsteadOfHidden,
      menuHover: {
        openOnHover: !!(raw.menuHover && raw.menuHover.openOnHover),
        delay: Number.isFinite(Number(raw.menuHover?.delay)) ? Number(raw.menuHover.delay) : 400
      },
      hideDefaultButtons: Object.assign({}, raw.hideDefaultButtons || {}),
      systemButtonLabels: Object.assign({}, raw.systemButtonLabels || {}),
      items: (raw.items || []).map((x, i) => ({
        type: x.type === 'menu' ? 'menu' : 'button',
        id: String(x.id || ('item_' + i)),
        parent: String(x.parent || ''),
        order: Number.isFinite(Number(x.order)) ? Number(x.order) : 0,
        command: String(x.command || ''),
        parameters: String(x.parameters || ''),
        matchExtensions: String(x.matchExtensions || ''),
        iconGlyph: String(x.iconGlyph || ''),
        hideIcon: !!x.hideIcon,
        showLabel: !!x.showLabel,
        labelText: String(x.labelText || ''),
        separatorBefore: !!x.separatorBefore,
        separatorAfter: !!x.separatorAfter
      }))
    };
  }

  function updateSubtitle() {
    const src = meta.loadedFromJson ? 'GUI config.json' : 'Windhawk Settings (unsaved to JSON)';
    const warn = meta.useGuiJson === false ? ' • Config Source set to Windhawk-only' : '';
    $('statusSubtitle').textContent = `Source: ${src}${warn}`;
  }

  function renderAll() {
    updateSubtitle();
    renderPreview();
    renderTree();
    renderBuiltins();
    renderLayout();
    if ($('tab-backup').classList.contains('active')) renderBackupTab();
  }

  async function sendPing() {
    try {
      await api('/api/ping', { method: 'POST' });
      pingFailures = 0;
      if (disconnected) setDisconnected(false);
    } catch {
      pingFailures++;
      if (pingFailures >= 2) setDisconnected(true);
    }
  }
  $('btnRetryConn').onclick = () => { pingFailures = 1; sendPing(); };

  async function loadInitial() {
    try {
      const data = await api('/api/config');
      pingFailures = 0;
      setDisconnected(false);
      meta = data._meta || {};
      state = normalizeConfig(data);
      applyTheme(meta.isDarkTheme !== undefined ? !!meta.isDarkTheme : matchMedia('(prefers-color-scheme:dark)').matches);
      selectedIdx = (window.innerWidth > 960 && state.items.length > 0) ? 0 : -1;
      showValidationErrors([]);
      setDirty(false);
      renderAll();
    } catch (e) {
      setDisconnected(true);
      showToast('Could not load config from File Explorer: ' + e.message, 'err');
    }
  }

  setInterval(sendPing, 15000);
  document.addEventListener('visibilitychange', () => { if (!document.hidden) sendPing(); });
  window.addEventListener('focus', sendPing);
  window.addEventListener('pagehide', () => {
    try { navigator.sendBeacon('/api/shutdown?token=' + encodeURIComponent(TOKEN)); } catch {}
  });

  loadInitial();
})();
</script>
</body>
</html>
)DECB_UI_JS3");
    return kHtml;
}

// ============================================================================
// Windhawk Mod Lifecycle Entry Points
// ============================================================================

// Initialize mod configuration and register FileExplorerExtensions.dll or
// LoadLibraryExW hooks
BOOL Wh_ModInit() {
    Wh_Log(L">");
    g_unloading = false;
    LoadSettings();

    if (GetFileExplorerExtensionsModuleHandle()) {
        if (!HookFileExplorerExtensionsIfLoaded(false)) {
            return FALSE;
        }
    } else {
        Wh_Log(L"FileExplorerExtensions.dll isn't loaded yet");
        HMODULE kernelBaseModule = GetModuleHandleW(L"kernelbase.dll");
        if (!kernelBaseModule) {
            return FALSE;
        }
        auto pKernelBaseLoadLibraryExW =
            reinterpret_cast<decltype(&LoadLibraryExW)>(
                GetProcAddress(kernelBaseModule, "LoadLibraryExW"));
        if (!pKernelBaseLoadLibraryExW) {
            return FALSE;
        }
        WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                       LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);
    }

    return TRUE;
}

// Scan all existing File Explorer windows once Windhawk applies initial hooks
void Wh_ModAfterInit() {
    Wh_Log(L">");
    HookFileExplorerExtensionsIfLoaded(true);
    for (HWND hWnd : GetFileExplorerWnds()) {
        RunFromWindowThread(
            hWnd, [](PVOID) { ScanCurrentThreadForCommandBars(); }, nullptr);
    }
}

// Signal imminent mod unload so hooks, timers, and queued callbacks cease new
// UI work
void Wh_ModBeforeUninit() {
    Wh_Log(L">");
    g_unloading = true;
}

// Stop loopback server, drain dispatches, remove injected XAML controls, and
// join workers
void Wh_ModUninit() {
    Wh_Log(L">");
    g_unloading = true;

    StopSettingsServer();

    while (g_pendingDispatches > 0) {
        Sleep(10);
    }

    for (HWND hWnd : GetFileExplorerWnds()) {
        Wh_Log(L"Removing buttons for window %08X",
               static_cast<DWORD>(reinterpret_cast<ULONG_PTR>(hWnd)));
        if (!RunFromWindowThread(
                hWnd, [](PVOID) { RemoveButtonsForCurrentThread(); },
                nullptr)) {
            Wh_Log(L"Couldn't reach the thread of window %08X",
                   static_cast<DWORD>(reinterpret_cast<ULONG_PTR>(hWnd)));
        }
    }

    while (g_uiCallsInProgress > 0) {
        Sleep(10);
    }

    ClearIconCache();

    {
        std::lock_guard<std::mutex> lock(g_launchThreadsMutex);
        if (!g_launchThreads.empty()) {
            Wh_Log(L"Waiting for %zu launch thread(s)", g_launchThreads.size());
        }
    }

    WaitForLaunchThreads();
}

// Reload settings and refresh CommandBar elements across all open File Explorer
// windows
void Wh_ModSettingsChanged() {
    Wh_Log(L">");
    if (g_unloading) {
        return;
    }
    LoadSettings();
    RefreshAllExplorerWindows();
}