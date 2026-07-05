# NAR — Tetris Games

> Two complete console **Tetris** games (MR. TETRIS and XYTRUS) built to exercise classic data structures.
> **Solo** · C++.

## Highlights
- **Data structures driving real gameplay:** circular/doubly-linked lists (next & hold blocks), queues,
  and a **hash-table leaderboard**.
- Full game loop: collision detection, rotation, and line-clear logic.
- User registration/login and an animated, color-coded ASCII interface.

Proudest: **the whole package** — a playable game with login, leaderboard, and animation, not just an algorithm exercise.

> Note: any username/password entries in the data files are **demo/decoy values**, not real credentials.

## Run
```bash
g++ mr_tetris.cpp -o mrtetris && ./mrtetris
g++ xytrus.cpp   -o xytrus   && ./xytrus
```
`C++` · linked lists · queues · hash tables · game loop
