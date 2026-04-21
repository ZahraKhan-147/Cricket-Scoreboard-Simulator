# Cricket Scoreboard Simulator

A C++ console-based cricket match simulator that handles toss, innings, scoreboard, and win/loss logic.

## Features
- Team selection (India, Pakistan, Australia, England)
- Toss simulation with batting/fielding choice
- Configurable overs (1-50)
- Realistic ball outcomes: runs, wickets, wides, no-balls
- Strike rotation after odd runs and over completion
- Scoreboard with player stats and strike rates
- Boundary and wicket sound effects (Windows Beep)
- Two innings with target chasing

## How to Run
Compile with any C++ compiler:

```bash
g++ main.cpp -o cricket.exe
./cricket.exe