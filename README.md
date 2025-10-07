# Connect 4 in C ("4 en Ratlla")

Implementation of the classic **Connect 4** game in C featuring a **Minimax** based AI (ready to be extended with alpha-beta pruning) so the computer can play against the human player.

## Features
- Classic 7 columns x 6 rows board (easy to adjust).
- Simple text/console rendering.
- AI based on Minimax (see `minimax.c`).
- Code split into two main modules: game logic (`4enratlla.c/.h`) and AI (`minimax.c/.h`).

## Project Structure
```
4enratlla.c            -> Main game loop / user interaction
4enratlla.h            -> Game definitions and prototypes
minimax.c              -> Minimax algorithm implementation
minimax.h              -> AI function prototypes
Entrega 4 en ratlla.cbp -> Code::Blocks project file (optional in Git)
bin/                   -> Compiled binaries (ignored by Git)
obj/                   -> Intermediate object files (ignored by Git)
```

## Build Instructions
### Requirements
- A C compiler (GCC / Clang / MinGW / MSVC). **GCC** with C11 standard is recommended.

### Windows (MinGW / MSYS2 / WSL)
```bash
gcc -std=c11 -O2 -Wall -Wextra 4enratlla.c minimax.c -o 4enratlla.exe
```

### Linux / macOS
```bash
gcc -std=c11 -O2 -Wall -Wextra 4enratlla.c minimax.c -o 4enratlla
```

If you use Code::Blocks, just open the project file (`.cbp`) and build from the IDE.

## Running
Windows:
```bash
./4enratlla.exe
```
Linux / macOS:
```bash
./4enratlla
```
Follow the on-screen prompts to choose the column where you want to drop your piece.

## License
This project is released under the MIT License. See the `LICENSE` file for details.

## Credits
Academic project (Advanced Programming). Original author: Miguel Ibáñez Molina.
