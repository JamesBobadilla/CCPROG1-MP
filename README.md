# CCPROG1 MP: Text-Based Life Simulation Game

A C console game in which the player levels up skills (such as math) through minigames and goes on outings to places like the Park, City Mall and Ostania Beach. Progress can be saved to and loaded from `savefile.txt`.

## Files

| File | Purpose |
| --- | --- |
| `Real.c` | Main version of the game |
| `withtime.c`, `time.c` | Versions with in-game time tracking |
| `TRYLOADING.c`, `hanggangsavemeron.c` | Save and load experiments |
| `gamepic.c`, `UTAK.c`, `boha.c`, others | Drafts and feature tests |
| `savefile.txt` | Sample save file |

## Build and run

```powershell
gcc -std=c99 -o game.exe Real.c
.\game.exe
```

Each `.c` file is a complete program on its own.
