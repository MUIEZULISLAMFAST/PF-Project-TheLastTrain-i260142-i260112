# The Last Train — CS-1002 Programming Fundamentals

## Project Structure
- `include/` — Header files
- `src/core/` — C++ implementation files
- `data/` — Building map, initial state, and input tests
- `out/` — Save-game and final summary files
- `docs/` — Project diagram, flowchart, and console screenshot
- `presentation/` — Project presentation

## Build and Run

Compile from the project root:

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Iinclude src/core/*.cpp -o last_train.exe
```

Run:

```powershell
.\last_train.exe
```

## Input Testing

Run the prepared tests from the project root:

```powershell
.\last_train.exe < data\test_invalid_main_menu.txt
.\last_train.exe < data\test_invalid_start_floor.txt
.\last_train.exe < data\test_invalid_move_boundary.txt
.\last_train.exe < data\test_rejected_nonadjacent_move.txt
.\last_train.exe < data\test_inspect_save_quit.txt
.\last_train.exe < data\test_continue_saved_game.txt
```

See `data/README_TESTS.txt` for the purpose and order of each test.

## Determinism Verification

1. Compile the project using the command above.
2. Run the same deterministic test twice from equivalent initial conditions.
3. Preserve the first generated `out/savegame.txt` as a reference copy.
4. Run the identical test again.
5. Compare both files:

```powershell
cmd /c fc /b reference_savegame.txt out\savegame.txt
```

If the files are identical, the command reports that no differences were found.

The same starting state, program build, and player input sequence should produce identical results.

## Presentation

The PowerPoint presentation is stored in `presentation/`.

## Group Members
- i260142
- i260112