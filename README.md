# Anime Tracker (C)

A menu-driven console program in C to keep track of the anime I watch.

## Features
- Add anime with genre, seasons, total episodes and episodes watched
- View all anime in a table with status (Not started / Watching / Finished)
- Check details of one anime, including episodes left
- Update watch progress
- Search by genre, case-insensitive (to recommend anime I have actually watched)
- Delete anime
- Summary of completed and incomplete anime
- Data is saved in `anime.txt` and loaded when the program starts
- Input validation: letters typed instead of numbers are rejected without crashing

## How to run
1. Compile: `gcc main.c -o anime_tracker`
2. Run: `./anime_tracker` (on Windows: `anime_tracker.exe`)

## Concepts used
Structs, arrays, strings, file handling (`fopen`, `fscanf`, `fprintf`), functions, input validation

## Known limitation
The save file uses `|` as a separator, so anime names and genres should not contain the `|` character.

## Author
A. M. Santhosh Aarya, ECE, RMK Engineering College
