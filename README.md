# macOS Window Behavior

A Steam theme for [Millennium](https://steambrew.app) that brings macOS window controls and frame styling to Windows.

## What it changes
- Moves the window controls (traffic lights) to the top-left with hover icons and unfocused state (`#d6d8db`).
- Adds a 1px black outer border and a subtle inner border to main windows, friends, chats, and popups.
- Hides the top menu bar (`Steam`, `View`, `Friends`, `Games`, `Help`) until you hover over each item.
- Fixes the friends header glow and chat tab spacing to match the macOS layout.

## How to install
1. Install [Millennium](https://steambrew.app).
2. Grab it from the Millennium Theme Store or download the latest zip from [Releases](https://github.com) and drop the folder inside `Steam\steamui\skins\`.
3. Select **macOS Window Behavior** in **Steam > Millennium > Themes** and restart the UI.

## Square corners on Windows 11 (optional)
Since Windows 11 rounds window corners at the OS level, CSS alone won't make them completely sharp. If you want true 90-degree corners:
1. Install [Windhawk](https://windhawk.net).
2. Create a new mod, paste the code from [`windhawk-square-corners.cpp`](windhawk-square-corners.cpp), and compile it.
