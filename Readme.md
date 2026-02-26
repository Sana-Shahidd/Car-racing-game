# 🏎️ 2 Player Car Racing Game (C++ | BGI Graphics)

![C++](https://img.shields.io/badge/C++-17-blue.svg)
![Graphics](https://img.shields.io/badge/Graphics-BGI-green)
![Platform](https://img.shields.io/badge/Platform-Windows-lightgrey)

A fast-paced **2-player car racing game** built in **C++** using **BGI Graphics (WinBGIm)**.  
Two players race in parallel lanes, collect nitro boosts, avoid obstacles, and survive through timed levels with increasing difficulty.

---

## 📑 Table of Contents

- [🎮 Game Preview](#-game-preview)
- [🚀 Project Highlights](#-project-highlights)
- [🎯 Game Features](#-game-features)
- [🏁 Win Condition](#-win-condition)
- [🎮 Controls](#-controls)
- [🖥️ Requirements](#-requirements)
- [📂 Project Structure](#-project-structure)
- [⚙️ How to Build & Run](#️-how-to-build--run)
- [🚀 Future Improvements](#-future-improvements)
- [🤝 Contribution](#-contribution)
- [📬 Contact](#-contact)

---

## 🎮 Game Preview

<p align="center">
  <img src="images/gameplay.png" width="800"/>
</p>

---

## 🚀 Project Highlights

- 🧱 Modular C++ project architecture  
- 🔄 Double buffering (page flipping)  
- 📦 Queue-based obstacle management (Linked List implementation)  
- 💥 Collision detection system  
- ⌨️ Real-time keyboard input handling  
- 📊 Score, lives, level, and timer management  

---

## 🎯 Game Features

### 👥 Two Player Mode
- 🏆 Independent score tracking  
- ❤️ Lives system  
- 🛣️ Lane-constrained movement  
- ⬆️⬇️⬅️➡️ Vertical and horizontal movement  
- ⚠️ Collision detection per player  

---

### 🚧 Obstacles & Rewards

| Type         | Color          | Effect                     |
|--------------|---------------|----------------------------|
| 🚧 Obstacle  | Magenta / Red | **-5 score**, **-1 life**  |
| ⚡ Nitro     | Green         | **+5 / +10 / +15 score**   |

- 📌 Managed using a Queue (Linked List)  
- 🖥️ Only visible objects rendered for performance  
- 🔁 Objects reset after collision  

---

### ⏱️ Level & Timer System

- Each level lasts **30 seconds**
- Difficulty increases per level
- Speed scales dynamically

Displays:
- 🎚️ Current level  
- ⏳ Remaining time  
- 🏆 Player scores  
- ❤️ Player lives  

---

## 🏁 Win Condition

- 🥇 Winner declared after completing all levels  
- 🤝 Tie if both players have equal scores  

---

## 🎮 Controls

| Player | Keys            | Action |
|--------|----------------|--------|
| P1     | W / S          | Move Up / Down |
| P1     | A / D          | Move Left / Right |
| P2     | ↑ / ↓          | Move Up / Down |
| P2     | ← / →          | Move Left / Right |

---

## 🖥️ Requirements

- 🪟 Windows (recommended for WinBGIm)
- 🛠️ MinGW / g++ compiler
- 🎨 WinBGIm installed and configured

---

## 📂 Project Structure

```bash
2-player-car-racing/
│
├── main.cpp
├── game.cpp
├── game.h
│
├── images/
│   └── gameplay.png
│
├── README.md
├── LICENSE
└── .gitignore
```

---

## ⚙️ How to Build & Run

### 🔨 Compile

```bash
g++ main.cpp game.cpp -o main -lbgi -lgdi32 -lcomdlg32 -luuid -loleaut32 -lole32
```

### ▶️ Run

```bash
./main
```

---

## 🚀 Future Improvements

- 🎨 Add car sprites and improved graphics  
- 🔊 Add background music and sound effects  
- 🧠 AI single-player mode  
- 💾 High score saving system  
- 🌍 Cross-platform support  
- 🏎️ Car selection system  

---

## 🤝 Contribution

Contributions are welcome!

1. Fork the repository  
2. Create a new branch  
3. Make your changes  
4. Submit a Pull Request  

---

## 📬 Contact

**Sana Shahid**

📧 Email: sanashahid2712@gmail.com  
🔗 LinkedIn: https://www.linkedin.com/in/sana-shahid  

---

⭐ If you found this project helpful, consider giving it a star!