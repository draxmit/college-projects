# NAR — Recruitment Games (Tetris + Candy Crush)

> Two complete console games built as the **technical qualifying project for New Assistant Recruitment
> (NAR)** — my university's selection program to become a **junior laboratory assistant**. **Solo** · C++.

## Context
**NAR (New Assistant Recruitment)** is the recruitment track for junior lab assistants at BINUS. This
data-structures project was the qualifying deliverable — two playable games built from scratch in C++.

## The games
- **MR. TETRIS** — a Tetris implementation: falling tetrominoes with rotation, collision, and line-clear logic.
- **XYTRUS** — a **Candy Crush-style match-3** game: a grid of tiles with swaps and cascading matches.

## Highlights
- **Classic data structures driving real gameplay** — linked lists / queues for piece and board flow, a
  grid/matrix for the match-3 board, and a **hash-table leaderboard**.
- Full game loops: rotation + line-clear (Tetris) and match-and-cascade (match-3).
- User registration/login and an animated, color-coded ASCII interface.

Proudest: **the whole package** — playable games with login, leaderboard, and animation, not just an
algorithm exercise (and enough to qualify for the assistant role).

> Note: any username/password entries in the data files are **demo/decoy values**, not real credentials.

## Run
```bash
g++ mr_tetris.cpp -o mrtetris && ./mrtetris     # Tetris
g++ xytrus.cpp    -o xytrus   && ./xytrus        # Candy Crush-style match-3
```
`C++` · linked lists · queues · grid/matrix · hash tables · game loops
