# 🐍 Snake Game – C++ Console (Windows)

A classic **Snake Game** implemented in **C++** using the **Windows Console API**.  
This project demonstrates console graphics, keyboard input handling, multithreading, file I/O, and sound playback on Windows.

> ⚠️ **Windows only** – the project relies on `Windows.h`, WinAPI console functions, and `PlaySound`.

---

## 🎮 Features

- Classic Snake gameplay
- Multiple maps and levels
- Real-time movement using multithreading
- Save & load game functionality
- Background music and sound effects
- Console-based UI with colors and ASCII/Unicode graphics
- Interactive main menu and settings menu
- Increasing speed and difficulty per level

---

## 🛠 Technologies Used

- C++
- Windows API (WinAPI)
- Multithreading (`<thread>`)
- Console manipulation (cursor, colors, window control)
- File I/O (`fstream`)
- Audio playback (`PlaySound`, `.wav` files)

---

## ⌨️ Controls

| Key | Action |
|----|--------|
| **W / A / S / D** | Move Up / Left / Down / Right |
| **P** | Pause game |
| **M** | Toggle game music |
| **L** | Save game |
| **ESC** | Exit game |
| **ENTER** | Select menu option |

---

## ▶️ Build & Run

### Requirements
- Windows OS
- Visual Studio or MinGW (g++)
- C++17 or later

### Compile (MinGW example)
```bash
g++ Source.cpp -o SnakeGame -lwinmm
```

### Run
```bash
SnakeGame.exe
```

---

## 📌 Notes

- Designed for learning **C++**, **WinAPI**, and **multithreading**
- Uses Unicode characters for better console graphics
- Can be refactored into an OOP design for better scalability

---

## 📜 License

This project is intended for educational purposes.  
Feel free to fork, modify, and improve it.
