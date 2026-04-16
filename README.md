# 🎮 Game Arena (C++ | OOP | FSM | AI Logic)

A console-based Game Arena developed in C++ that supports both Player vs Player (PvP) and Player vs Computer (PvC) modes.  
The project demonstrates structured software design using Object-Oriented Programming and Finite State Machine (FSM) principles.

---

## 🚀 Features

- 🎯 Supports **PvP (Player vs Player)** and **PvC (Player vs Computer)** modes  
- 🧠 Implements **Finite State Machine (FSM)** for structured game flow  
- 🤖 Rule-based **AI system for PvC mode**  
- 🔄 Smooth transitions between game states  
- 🧩 Modular and reusable **OOP-based architecture**  
- 📊 Handles game outcomes: Win / Lose / Draw  

---

## 🧠 Core Concepts Used

- Object-Oriented Programming (OOP)
- Finite State Machine (FSM)
- Rule-Based AI Logic
- Game State Management
- Structured System Design

---

## 🎮 Game Flow (FSM Design)

The game follows a structured state system:

- Start State  
- Player Turn State  
- AI Turn State (PvC Mode)  
- Move Processing State  
- Win / Lose / Draw State  
- Restart / Exit State  

---

## 🛠️ Tech Stack

- C++
- Standard Template Library (STL)

---

## 📂 Project Structure
GameArena/
│
├── src/
│ ├── character.cpp
│ ├── factory.cpp
│ ├── game.cpp
│ ├── leaderboard.cpp
│ ├── main.cpp
│ ├── utils.cpp
│ ├── weapon.cpp
│
├── include/
│ ├── character.h
│ ├── factory.h
│ ├── game.h
│ ├── leaderboard.h
│ ├── utils.h
│ ├── weapon.h
│
├── project_final.cpp # Combined version of all logic (monolithic build/testing file)

## 🧠 Design Approach

- The project is primarily structured into modular components inside `src/` and `include/` directories.
- Each module handles a specific responsibility (Character, Game Logic, Weapons, Factory, etc.).
- `project_final.cpp` is an additional consolidated file used for testing and combining all logic into a single executable version during development.

- ## ▶️ How to Run

### 🔹 Prerequisites
- C++ compiler (GCC / MinGW / MSVC)
- Basic knowledge of terminal/command line

---

### 🔹 Method 1: Run Modular Version (Recommended)

1. Open terminal in the project root folder  
2. Compile all source files together:
3. Run the program
```bash id="compile_modular"
g++ src/*.cpp -I include -o game
for running :
./game
