<div align="center">
  <img src="intro.png" alt="ECU++ GAMES Logo" width="380"/>
  <h1>🎮 MECHATRIX</h1>
  <p><b>A modern, feature-packed C++17 & raylib arcade Tetris game</b></p>

  ![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
  ![raylib](https://img.shields.io/badge/raylib-5.0-EA2845?style=for-the-badge&logo=raylib&logoColor=white)
  ![Platform](https://img.shields.io/badge/Platform-Windows-0078D6?style=for-the-badge&logo=windows&logoColor=white)
  ![Status](https://img.shields.io/badge/Status-Completed-2EA043?style=for-the-badge)
</div>

---

## ✨ Key Features

- **🕹️ Three Distinct Game Modes:**
  - **Classic:** Endless survival with progressive speed scaling every 5 lines cleared.
  - **Sprint (40L):** Race against the clock to clear 40 lines as fast as possible.
  - **Ultra (2 Min):** Score as many points as you can within a strict 2-minute timer.
- **🎨 Switchable Visual Themes:** Instantly toggle between **Classic**, **Neon Cyber**, and retro **GameBoy** palettes with persistent settings.
- **⚡ Modern Tetris Mechanics:**
  - **7-Bag Randomizer** for fair piece distribution.
  - **Ghost Piece** projection for accurate placement.
  - **Hold / Swap** system (`C` or `Shift`).
  - **Wall Kicks & Lock Delay** (0.40s grace period with up to 10 move resets).
- **🔊 Dynamic Audio & Juice:** Line-clear flashes, screen shake on hard drops and Tetris clears, floating score/combo popups, and automatic music pitch acceleration when the stack enters the danger zone.
- **🏆 Per-Mode Leaderboard:** Automatically saves and ranks top scores and best sprint times locally.

---

## 🎯 Controls

| Key | Action |
| :--- | :--- |
| **`LEFT` / `RIGHT`** | Move piece horizontally (with DAS auto-shift) |
| **`DOWN`** | Soft drop (+1 pt per cell) |
| **`UP` / `SPACE`** | Rotate piece clockwise (with wall kicks) |
| **`ENTER`** | Hard drop (+2 pts per row) |
| **`C` / `SHIFT`** | Hold / Swap current piece |
| **`P`** | Pause / Resume game |
| **`M`** | Mute / Unmute audio |
| **`L` / `TAB`** | Open Leaderboard |
| **`F1` / `F2` / `F3`** | Controls / Settings & Themes / Credits |
| **`N`** | Switch Player |

---

## 🛠️ How to Build & Run

### Option 1: Play Immediately (Windows)
1. Go to the **[Releases](../../releases)** section on the right sidebar.
2. Download the latest `Mechatrix-Windows.zip` archive.
3. Extract all files and run **`Mechatrix.exe`**.

### Option 2: Build from Source
1. Open `TetrisRaylib.vcxproj` in **Visual Studio 2022**.
2. Ensure **raylib** is linked in your project configuration (or installed via vcpkg).
3. Select **Release | x64** and build the solution (`Ctrl + Shift + B`).
4. Make sure `Font/`, `Sounds/`, `icon.png`, and `intro.png` are in the same working directory as the executable.

---

## 👨‍💻 Development Team — ECU++ GAMES

Developed as an Advanced Programming project at the **Faculty of Engineering and Technology, Egyptian Chinese University (ECU)** — *Group G1-2*.

- **Ahmed Tarek**
- **Ahmed Hassan**
- **Alaa Hussein**
