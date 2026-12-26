# Notes on the game's own pause menu (EU, SLES_549.51)

Why PC settings is not a row inside the game's pause menu: the row list is driven by script bytecode loaded from the
game's data, not by program code, so adding a row means patching script data for every region and language.

What was found (EU addresses; the USA layout is shifted, see the scripts used):
- The game's pause flag is the word at 0x00266DE8: 1 while the pause menu is open, 0 otherwise. Written by one function at 0x00170A38.
- The pause menu rows are widget records packed in a pool from 0x00281B88: a header of 0x2C bytes (previous-record pointer, x, y,
  scale, 1.0, three zero words, 640, 448, colour word) followed by the label text inline. The selected row has the colour word
  0x80008080 (others 0x80808080) and scale 1.375 (others 1.1).
- The list heads sit at 0x00266940 (rows, pointing at the last row) and 0x00266990 (title).
- The cursor index is at 0x00856A84 in a heap object that no global points at. Moving Down from the last row steps the index
  through 4..7 within one frame and then wraps to 0, so the menu has 8 slots with 4 empty ones.
- The code seen around the cursor is the script engine (a handler table called through jalr), so the menu logic is script data.
- The label text is not in the program file; it comes from the loaded string table.

Tools: PS2_WATCH / PS2_TRACK of the runner, and the quick-save states (the RAM starts at a fixed offset inside the file).
The host reads the pause flag (host\window.cpp, pause_watch) only to show a hint and to log when the menu opens and closes.
