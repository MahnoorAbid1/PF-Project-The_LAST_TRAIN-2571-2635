# The Last Train

CS-1002 Programming Fundamentals semester project. A deterministic text-based
rescue game in C++ (no classes), set in a 5-floor building with 20 rooms.

**Group:** 2571 Mahnoor Abid, 2635 Abdul Rafay Ihsan

## Build

From the repository root:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
```

This compiles with no warnings.

## Run

Run from the repository root, because the program uses relative paths
(`./data/...`, `./out/...`):

```bash
mkdir -p out
./last_train
```

## Commands

| Command | Description |
|---|---|
| `move <floor> <room>` | Move to a connected room |
| `inspect` | Search the current room |
| `collect <symbol>` | Pick up an item |
| `use <symbol>` | Use an item |
| `unlock <code>` | Open the cabinet (e.g. `unlock 427`) |
| `save` | Save the game to `out/savegame.txt` |
| `load` | Load the game from `out/savegame.txt` |
| `quit` | End the game |

## Files

- `data/building.txt`: static map
- `data/initial-state.txt`: starting state
- `out/savegame.txt`: saved game snapshot
- `out/game_summary.txt`: game summary, written when the game ends
- `out/`: contains one completed sample run

## Verifying deterministic output

The game gives identical results for identical inputs.

1. Put the commands in a text file, e.g. `data/test_input.txt` (one command per line, ending with `quit`).
2. Run the game twice and compare the summaries:

```bash
./last_train < data/test_input.txt
cp out/game_summary.txt out/run1.txt
./last_train < data/test_input.txt
diff out/game_summary.txt out/run1.txt
```

3. `diff` prints nothing when the two runs are identical. Delete `out/run1.txt`
   afterwards.