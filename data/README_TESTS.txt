THE LAST TRAIN - INPUT TEST FILES
=================================

IMPORTANT
---------
Run each command from the PROJECT ROOT folder (the folder containing
last_train.exe and the data folder). These files provide standard input to
the console program; they do not automatically check pass/fail results.

TEST FILES
----------

1) test_invalid_main_menu.txt
   Checks that non-numeric input at the main menu is rejected and the user
   can then start a new game and quit normally.

2) test_invalid_start_floor.txt
   Checks that an out-of-range starting floor is rejected and the user can
   enter a valid starting location afterward.

3) test_invalid_move_boundary.txt
   Checks that a target floor outside the supported 1-5 range is rejected.
   The blank line supplies the game's "Press Enter to continue" input.

4) test_rejected_nonadjacent_move.txt
   Starts at Floor 1, Room 1 and requests Floor 5, Room 4 directly. The move
   should be rejected because it is not a direct transition. The blank line
   supplies the continue prompt.

5) test_inspect_save_quit.txt
   Starts a new game at Floor 1, Room 1, inspects the room, saves, and quits.
   Run this before the continue-saved-game test.

6) test_continue_saved_game.txt
   Loads the save produced by test_inspect_save_quit.txt and quits. It depends
   on a valid out/savegame.txt already existing. Do not run it first.

7) test_determinism.txt
   Repeats the same new-game, inspection, and save sequence. Run it twice
   from the same project/data setup. Compare out/savegame.txt after each run;
   the saved state should be identical when the program and input are the same.

RUNNING THE TESTS (POWERSHELL)
------------------------------

.\last_train.exe < data\test_invalid_main_menu.txt
.\last_train.exe < data\test_invalid_start_floor.txt
.\last_train.exe < data\test_invalid_move_boundary.txt
.\last_train.exe < data\test_rejected_nonadjacent_move.txt
.\last_train.exe < data\test_inspect_save_quit.txt
.\last_train.exe < data\test_continue_saved_game.txt
.\last_train.exe < data\test_determinism.txt

NOTES
-----
- Run from the project root so relative paths such as data/building.txt and
  out/savegame.txt resolve correctly.
- Ensure the out folder exists before running save/load tests.
- The continue test requires the save test to have completed successfully.
- For determinism, run test_determinism.txt twice from a clean, equivalent
  starting setup and compare the generated savegame.txt files.
- If your current code changes the main menu or command prompts, update the
  corresponding input sequence to match those prompts.
