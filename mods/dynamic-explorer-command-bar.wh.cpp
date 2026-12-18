// ==WindhawkMod==
// @id              dynamic-explorer-command-bar
// @name            Dynamic Explorer Command Bar
// @description     Add custom buttons, dropdown menus, and standalone native shell extension menus (WinRAR, 7-Zip, etc.) to the Windows 11 File Explorer command bar
// @version         1.2.0
// @author          ArvindSaini978
// @github          https://github.com/ArvindSaini978
// @homepage        https://github.com/ArvindSaini978/my-windhawk-mods
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ladvapi32 -lgdi32 -lole32 -loleaut32 -lruntimeobject -lshell32 -lshlwapi -luser32 -luuid
// @license         MIT
// ==/WindhawkMod==

// clang-format off

// ==WindhawkModReadme==
/*
# Dynamic Explorer Command Bar

Customize, automate, and extend the **Windows 11 File Explorer command bar** with custom buttons, nested dropdown menus, standalone native shell extension menus (WinRAR, 7-Zip, TeraCopy, NanaZip, etc.), smart argument tokens, and dynamic extension-based visibility rules.

![Dynamic Command Bar Demo](https://raw.githubusercontent.com/ArvindSaini978/my-windhawk-mods/refs/heads/master/assets/decb_preview.gif)

Designed for Windows 11 with the WinAppSDK (WinUI 3) File Explorer.

---

## Key Features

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

## Native Shell Extension Menus (`shell:clsid:`)

Create a `menu` item and set its **Command** to `shell:clsid:{GUID}` (or `clsid:{GUID}`). When opened, the mod initializes only that COM handler with Explorer's current selection (or active folder background if nothing is selected) and renders its commands natively inside a WinUI `MenuFlyout`.

* **WinRAR (64-bit):** `shell:clsid:{B41DB860-64E4-11D2-9906-E49FADC173CA}`
* **7-Zip (64-bit):** `shell:clsid:{23170F69-40C1-278A-1000-000100020000}`
* Single-root cascading menus (like WinRAR's top-level `"WinRAR >"` submenu) are automatically unwrapped for one-click access.
* Static child items assigned to the same `Parent Menu ID` can still be combined underneath the shell extension's native items.

---

## Built-in Shell Actions & Command Prefixes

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
        Executable path (prefix with 'silent:' or 'hidden:' to suppress console windows, e.g. 'silent:pwsh.exe'), internal command ('internal:' or 'int:'), or native shell extension handler for menu items ('shell:clsid:{GUID}', e.g. WinRAR 'shell:clsid:{B41DB860-64E4-11D2-9906-E49FADC173CA}').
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

#include <windhawk_utils.h>
#include <windows.h>

#include <Unknwn.h>
#include <exdisp.h>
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

// Operational limits and indices for built-in buttons and hosted shell menus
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

// Thread-safe global configuration store holding all parsed Windhawk settings
struct ModSettings {
    std::mutex mutex;
    bool placeOnSecondaryBar = true;
    bool disabledInsteadOfHidden = false;
    bool openMenuOnHover = false;
    int menuHoverDelay = 400;
    std::vector<ActionItem> items;
    bool hideDefaultButtons[kDefaultButtonCount] = {};
    bool hideSeparatorAfterButton[kDefaultButtonCount] = {};
    bool hideMoreButton = false;
    std::wstring customLabels[kDefaultButtonCount];
};

static ModSettings g_settings;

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
// String Manipulation & Command Path Resolution Utilities
// ============================================================================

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
// secondary token passes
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
    // unquoted for composite paths)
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
// Icon Extraction, Premultiplied Bitmap Decoding & Theme-Aware Caching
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

// Parse a single literal glyph character or hex codepoint string (e.g. "E713")
static std::wstring ParseGlyphSetting(PCWSTR glyphSetting) {
    if (!glyphSetting[0]) {
        return std::wstring();
    }
    if (!glyphSetting[1]) {
        return std::wstring(1, glyphSetting[0]);
    }
    for (PCWSTR p = glyphSetting; *p; p++) {
        if (!iswxdigit(*p)) {
            Wh_Log(L"%s is not a glyph code point", glyphSetting);
            return std::wstring();
        }
    }
    unsigned long parsed = wcstoul(glyphSetting, nullptr, 16);
    if (parsed > 0 && parsed <= 0xFFFF) {
        return std::wstring(1, static_cast<WCHAR>(parsed));
    }
    return std::wstring();
}

// Detect whether an icon setting string represents a file/shell path or
// executable name
static bool LooksLikeIconPath(std::wstring const& iconSetting) {
    if (iconSetting.empty()) {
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

// Try creating a WinUI ImageIcon directly for raster/vector image files (.png,
// .jpg, .bmp, .svg)
static winrt::Microsoft::UI::Xaml::Controls::IconElement
TryCreateDirectImageFileIcon(std::wstring const& rawPath) try {
    std::wstring cleaned = TrimWhitespaceAndQuotes(rawPath);
    if (!cleaned.empty() && cleaned.front() == L'@') {
        cleaned = TrimWhitespaceAndQuotes(cleaned.substr(1));
    }

    std::wstring expanded = ExpandEnvVars(cleaned);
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
            expanded = TrimWhitespaceAndQuotes(expanded.substr(0, comma));
        }
    }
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
// ExtractIconExW -1 quirk)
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
    std::wstring cleaned = TrimWhitespaceAndQuotes(iconPath);
    if (!cleaned.empty() && cleaned.front() == L'@') {
        cleaned = TrimWhitespaceAndQuotes(cleaned.substr(1));
    }

    std::wstring expanded = ExpandEnvVars(cleaned);
    int iconIndex = 0;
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
            iconIndex = _wtoi(idxPart.c_str());
            expanded.resize(comma);
        }
    }

    expanded = TrimWhitespaceAndQuotes(expanded);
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

    if (IsCommandMatch(cmd, L"OpenWith")) {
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
                // Inspect actual HMENU count so non-strict handlers returning
                // S_OK (0) still work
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
                // Single root command without sub-items: render directly with
                // tooltip and check state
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

    // Save original label, automation name, label position, and compact state
    // once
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

    // Track all three DependencyProperty callbacks for deterministic cleanup on
    // unload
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
// Custom Toolbar Buttons, Dynamic Dropdown Menus & Shell-Hosted Flyouts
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
                // Remove trailing separator if nested static entries produced
                // nothing
                if (subMenu.Items()
                        .GetAt(subMenu.Items().Size() - 1)
                        .try_as<winrt::Microsoft::UI::Xaml::Controls::
                                    MenuFlyoutSeparator>()) {
                    subMenu.Items().RemoveAtEnd();
                }
            }
        }

        if (subMenu.Items().Size() == 0) {
            // Preserve disabled submenu when disabledInsteadOfHidden is active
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
            // Collapse empty non-shell submenus when every child was filtered
            // out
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

                // Release prior menu items and COM shell sessions before
                // rebuilding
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

                // Populate standalone native shell extension items first when
                // configured
                size_t nativeAppended = 0;
                if (hasRootShellHost && activeView) {
                    if (auto session = PopulateHostedShellMenu(
                            rootShellClsid, hWnd, activeView.get(),
                            flyout.Items(), currentTheme, &nativeAppended)) {
                        activeSessions->push_back(std::move(session));
                    }
                }

                // Filter and resolve static child items (and any nested
                // shell:clsid submenus)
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

                    // Strip trailing divider if nested submenus all resolved
                    // empty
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

    // Defer COM shell session teardown until after any pending item Click
    // handler runs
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

// Inject configured custom buttons, menus, and separators into the target
// CommandBar
static void EnsureActionButtons(
    winrt::Microsoft::UI::Xaml::Controls::CommandBar const& commandBar) {
    if (g_unloading || HasOurElements(commandBar)) {
        return;
    }

    bool openMenuOnHover;
    int menuHoverDelay;
    std::vector<ActionItem> items;
    {
        std::lock_guard<std::mutex> lock(g_settings.mutex);
        openMenuOnHover = g_settings.openMenuOnHover;
        menuHoverDelay = g_settings.menuHoverDelay;
        items = g_settings.items;
    }

    if (items.empty()) {
        return;
    }

    Wh_Log(L"Adding %zu items to command bar", items.size());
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

    // Use lightweight zero-I/O context on the UI thread when none was supplied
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

    // Collect our custom buttons and separators in a single O(C) scan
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

            // Detect visible ShellTabWindowClass so tab switches refresh
            // cachedBrowser immediately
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

            // Include selection item names (and folder name if labels use
            // tokens) to catch F2 renames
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
// Cross-Thread Window Dispatch & O(N log N) Hierarchical Settings Loader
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

// Parse Windhawk settings and construct sorted dropdown menu trees in O(N log
// N)
static void LoadSettings() {
    ClearIconCache();

    std::lock_guard<std::mutex> lock(g_settings.mutex);

    g_settings.placeOnSecondaryBar =
        Wh_GetIntSetting(L"placeOnSecondaryBar") != 0;
    g_settings.disabledInsteadOfHidden =
        Wh_GetIntSetting(L"disabledInsteadOfHidden") != 0;

    for (int i = 0; i < kDefaultButtonCount; i++) {
        g_settings.hideDefaultButtons[i] =
            Wh_GetIntSetting(L"hideDefaultButtons.%s",
                             kDefaultButtons[i].settingKey) != 0;
    }

    g_settings.hideMoreButton =
        Wh_GetIntSetting(L"hideDefaultButtons.moreOptions") != 0;

    memset(g_settings.hideSeparatorAfterButton, 0,
           sizeof(g_settings.hideSeparatorAfterButton));
    g_settings.hideSeparatorAfterButton[kNewButtonIndex] =
        Wh_GetIntSetting(L"hideDefaultButtons.separatorAfterNew") != 0;
    g_settings.hideSeparatorAfterButton[kDeleteButtonIndex] =
        Wh_GetIntSetting(L"hideDefaultButtons.separatorAfterDelete") != 0;
    g_settings.hideSeparatorAfterButton[kViewButtonIndex] =
        Wh_GetIntSetting(L"hideDefaultButtons.separatorAfterView") != 0;

    for (int i = 0; i < kDefaultButtonCount; i++) {
        auto labelSetting = WindhawkUtils::StringSetting::make(
            L"systemButtonLabels.%s", kDefaultButtons[i].settingKey);
        g_settings.customLabels[i] =
            TrimWhitespaceAndQuotes(labelSetting.get());
    }

    g_settings.openMenuOnHover =
        Wh_GetIntSetting(L"menuHover.openOnHover") != 0;
    int menuHoverDelay = Wh_GetIntSetting(L"menuHover.delay");
    g_settings.menuHoverDelay = menuHoverDelay >= 0 ? menuHoverDelay : 0;

    std::vector<ActionItem> flatItems;
    std::unordered_map<std::wstring, std::vector<size_t>> childrenByParent;
    std::unordered_set<std::wstring> validMenuIds;

    for (int i = 0; i < 200; i++) {
        WCHAR prefix[64];
        swprintf(prefix, ARRAYSIZE(prefix), L"items[%d]", i);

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

        // Guard against NaN/Inf order values so std::stable_sort never sees
        // invalid ordering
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

        size_t currentIndex = flatItems.size();
        if (item.isMenu || IsShellClsidCommand(item.command)) {
            validMenuIds.insert(ToLower(item.id));
        }
        if (!item.parent.empty()) {
            childrenByParent[ToLower(item.parent)].push_back(currentIndex);
        }
        flatItems.push_back(std::move(item));
    }

    // Collect and sort top-level toolbar items while preserving list order on
    // ties
    std::vector<ActionItem> rootItems;
    std::vector<bool> attachedItemIndices(flatItems.size(), false);
    for (size_t i = 0; i < flatItems.size(); i++) {
        if (flatItems[i].parent.empty()) {
            rootItems.push_back(flatItems[i]);
            attachedItemIndices[i] = true;
        }
    }

    std::stable_sort(rootItems.begin(), rootItems.end(),
                     [](const ActionItem& a, const ActionItem& b) {
                         return a.order < b.order;
                     });

    // Attach pre-indexed submenu children recursively with cycle and depth
    // protection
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

    // Warn in O(N) time if any child item was unreachable due to invalid or
    // cyclic parent ID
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

    g_settings.items = std::move(rootItems);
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

// Drain queued dispatches, remove injected XAML elements on UI threads, and
// join worker threads
void Wh_ModUninit() {
    Wh_Log(L">");
    g_unloading = true;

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
    for (HWND hWnd : GetFileExplorerWnds()) {
        RunFromWindowThread(
            hWnd, [](PVOID) { RefreshButtonsForCurrentThread(); }, nullptr);
    }
}