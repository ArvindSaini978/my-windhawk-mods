# Drag to Scroll

Hold **`Ctrl` + Right-Click** (or just **Right-Click**) and drag your mouse to scroll naturally and effortlessly across desktop apps—including web browsers (Chrome, Edge, Firefox), documents (Word, PDFs), code editors (VS Code), and File Explorer.

## 🖼️ Previews

### Vertical & Horizontal Scrolling with Dynamic Axis Switch
![Drag to Scroll Demo 1](https://raw.githubusercontent.com/ArvindSaini978/my-windhawk-mods/184ab477137312a69ee86468c2e7a34ba7e5a4fb/assets/dts_preview_1.webp)

### Hands-Free Continuous Cruising
![Drag to Scroll Demo 2](https://raw.githubusercontent.com/ArvindSaini978/my-windhawk-mods/184ab477137312a69ee86468c2e7a34ba7e5a4fb/assets/dts_preview_2.webp)

---

## ⚡ Quick Start (How to Use)

* **Choose Your Trigger:** Go to settings to select your preferred activation method: `Ctrl + Right-Click` (deliberate, supports cruising) or `Right-Click Only` (seamless, disables cruising).
* **To Scroll:** Hold down your chosen trigger, and move your mouse up, down, left, or right.
* **To Stop:** Release the Right Mouse Button.
* **Normal Right-Click:** Just click the Right Mouse Button in place without dragging—it passes straight through to open your context menus as usual, regardless of which trigger mode you use.
* **Need an App's Own Ctrl + Right-Click?** Just tap `Ctrl + Right-Click` in place without moving your mouse—it passes straight through to trigger the app's native shortcut or context menu as usual.
* **Hands-Free Cruising (Optional):** Turn on *Continuous Cruising* in settings. Drag to start moving, keep holding your chosen anchor key (`Ctrl` or Right-Click) while releasing the other button, and the page will glide continuously on its own. Releasing the anchor key, clicking, spinning the scroll wheel, or pressing a key stops the glide instantly.
* **To Glide with Inertia (Optional):** Turn on *Inertial (Momentum) Scrolling* in settings, then release a drag—or let go of your cruising anchor—to let the page glide smoothly to a natural stop, just like a smartphone or precision touchpad. Pausing briefly before releasing stops dead for exact line-by-line control.
* **To Stop or Interact Mid-Glide:** Left-click, right-click, press a key, or spin your scroll wheel at any time—the inertial glide stops immediately and your click or keypress goes straight through on the first try. You can also hold your drag trigger and move to seamlessly catch and start a new drag.

---

## 🛡️ Recommended Setup (Best Balance of Control & Safety)

While **Continuous Cruising**, **Out-of-Bounds Dragging**, and **Inertial Scrolling** are disabled by default (and **Axis Mode** defaults to `Locked Axis`) to keep initial scrolling simple and predictable, enabling them together unlocks the full power of the mod. Here is the recommended configuration:

* **Trigger Key Combination:** `Ctrl + Right-Click (Supports Cruising)` — Preserves native right-click dragging in File Explorer, browsers, and creative tools while unlocking hands-free cruising.
* **Axis Mode:** `Dynamic Axis Switch (Switch Axis Mid-Drag)` — Keeps straight vertical or horizontal drags locked on track while letting you smoothly turn between axes mid-drag without releasing the mouse button (requires **Enable Horizontal Scrolling**).
* **Allow Out-of-Bounds Dragging:** `Enabled` — Lets you drag and cruise comfortably without stopping when your cursor crosses window borders or reaches the edge of your monitor.
* **Continuous Cruising (Hands-Free):** `Enabled` — Glide through long articles, logs, and source code effortlessly.
* **Cruising Anchor Key:** `Hold Right-Click (Release Ctrl)` — **Recommended.**
* **Dynamic Velocity Mode:** `Standard (Smooth & Controlled)` — Gives you 1:1 precision on slow movements with a gentle boost on quick flicks.
* **Ultra-Smooth Scrolling:** `Enabled` — Delivers fluid, trackpad-style scrolling increments.
* **Inertial (Momentum) Scrolling:** `Enabled` (Glide Distance `30`) — Delivers a natural, smoothly slowing glide after releasing a drag or ending a cruise.

> 💡 **Why choose "Hold Right-Click" as your Cruising Anchor?**
> When you keep the Right Mouse Button held down to cruise (releasing `Ctrl`), the scrolling window keeps hold of mouse input. Compared to the `Hold Ctrl` anchor during out-of-bounds dragging, this gives you two practical benefits:
> 1. **Safer Stop Clicks:** Because mouse clicks stay directed to the scrolling window while Right-Click is held, stopping the glide won't accidentally click windows behind it—even if your cursor is over Administrator apps (like Task Manager), Windows system surfaces (Start Menu, Settings, Calculator), or classic Command Prompt windows.
> 2. **Consistent Custom Cursor:** Because a physical mouse button remains held, Windows keeps the custom high-contrast cruising cursor visible across the screen instead of reverting to the standard arrow outside the window.

---

## ✨ Why You'll Love It (Key Highlights)

* 🎛️ **Customizable Triggers:** Choose between the deliberate `Ctrl + Right-Click` or the seamless `Right-Click Only` mode to perfectly match your workflow.
* 🎯 **Smart Axis Control:** Keep scrolling strictly on track with **Locked Axis** to prevent accidental diagonal wobbling, or enable **Dynamic Axis Switch** to deliberately turn between vertical and horizontal scrolling mid-drag without ever releasing the mouse button.
* 👁️ **High-Contrast, All-Surface Cursors:** Custom drag cursors with protective outlines are built directly into the mod. Whether you use pure Dark Mode, bright white documents, or customized themes, the cursor stays crisp, sharp, and easy to follow.
* 🔍 **Zero Accidental Zooming:** Holding `Ctrl` while scrolling in web browsers usually messes up your page zoom. If you use the `Ctrl + Right-Click` trigger, this mod automatically shields your browser during dragging, cruising, and inertial scrolling, so you never accidentally zoom in or out.
* 🚀 **Consistent Dynamic Velocity:** Choose your preferred flick responsiveness (`Off`, `Gentle`, `Standard`, `Fast`, or `Ultra Fast`) that feels consistently smooth whether you use a standard office mouse or a high-speed gaming mouse.
* 🪟 **Seamless Out-of-Bounds Dragging *(Optional)*:** Enable this in settings to keep scrolling smoothly even if your mouse cursor wanders off the edge of the window or screen.
* 📱 **Touchscreen or Traditional Feel:** Choose between natural pull-to-scroll (moving down drags content down, just like a phone or tablet) or classic wheel style in settings.
* 🌊 **Inertial (Momentum) Scrolling *(Optional)*:** Release a drag or cruise anchor for a smooth, natural glide with instant click-through stopping, smart pause detection, and adjustable glide distance.

---

## ⚠️ Compatibility & Good to Know

* **Third-Party Smooth-Scrolling Mods / Extensions:** If you use another system-wide smooth-scrolling mod or browser extension alongside Inertial Scrolling and notice double-smoothing or sluggish stops, disable **Inertial (Momentum) Scrolling** (or both **Inertial (Momentum) Scrolling** and **Ultra-Smooth Scrolling**) in settings.
* **Right-Click Only Mode Trade-offs:** If you select the "Right-Click Only" trigger, cruising is disabled and right-mouse dragging is overridden globally. Native right-drag features in other apps (like Explorer's right-drag file copying or browser mouse gestures) will trigger scrolling instead. Additionally, quickly tapping right-click may occasionally register as a double-right-click in certain list views.
* **Cruising Cursor Visibility:** When using the "Hold Ctrl" cruising anchor, your custom drag cursor will revert to the standard Windows arrow anytime it leaves the application window (such as hovering over the desktop, taskbar, or other apps). This happens because Windows requires a physical mouse button to be held down to keep a custom cursor visible globally. Use the "Hold Right-Click" anchor if you want the custom cursor to stay visible across the entire screen.
* **Cross-Process Cruising Clicks (Ctrl-Anchor Mode):** When cruising with the `Ctrl` anchor and Out-of-Bounds dragging enabled, clicking on standard desktop apps (like browsers, Notepad, or File Explorer) stops the glide cleanly without clicking the app behind your cursor. However, clicking on Windows system surfaces (Start Menu, Settings, Calculator), Administrator windows (like Task Manager) from a standard app, or classic Command Prompt windows (`conhost.exe`) will stop cruising while allowing that click through.
* **Microsoft Store & Modern UWP Apps (Not Supported):** Modern packaged apps installed from the Microsoft Store (such as Calculator, Weather, Microsoft To Do) as well as Windows system surfaces handle mouse input differently from classic desktop apps and are not supported.
* **Online Games & Anti-Cheat Protection:** Software with native `Ctrl + Right-Click` dragging shortcuts (such as Blender or CAD applications) or games protected by anti-cheat systems (e.g., Vanguard, BattlEye, Easy Anti-Cheat) may conflict with global mouse hooks. You can safely exclude those specific programs under the mod's **Advanced** tab in Windhawk.
* **Portable Windhawk & Elevation:** The mod works in Administrator apps when using the standard Windhawk service. If you are using portable Windhawk without running it as Administrator, elevated application windows cannot be targeted.
* **Console Windows (`conhost.exe`):** This mod intentionally excludes classic Command Prompt windows (`conhost.exe`) by default for input compatibility.

---

### 🧩 More from this author
* **[Explorer Custom Shortcuts](https://windhawk.net/mods/explorer-custom-shortcuts)** – Customizable keyboard shortcuts for File Explorer: open terminal, copy paths, create files/folders, toggle hidden items, and launch apps with hotkeys.
* **[WinRAR Tweaks](https://windhawk.net/mods/winrar-tweaks)** – All-in-one quality-of-life enhancements for WinRAR that modernize navigation and file size readability without altering archive behavior.

### Author & Attribution
* **Created and maintained by ArvindSaini978 ([GitHub](https://github.com/ArvindSaini978)).**
