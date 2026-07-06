# Boogle — Slang Dictionary on a Trie

> A console **slang dictionary** built on a Trie — insert/update, exact lookup, and prefix search — wrapped
> in a styled, keyboard-navigated ASCII interface. **Solo** · C.

## The story
The data-structures brief was "use a Trie for something." Most people stop at insert-and-search; I wanted a
small tool that actually feels finished — so Boogle does live **prefix search** (type a few letters, see
every slang word beneath them) and ships with a colored, navigable menu. The interesting engineering is
making prefix enumeration fast and the interaction pleasant, in plain C.

## What it does
Store slang terms with their meanings, look them up exactly, update them, and — the fun part — **enumerate
every word under a prefix** by walking the subtree. Navigation is a `getch()`-driven ASCII menu.

## How it works
- **Trie with 62 children per node** (`0-9`, `a-z`, `A-Z`) for case-sensitive alphanumeric keys.
- **Insert/update** stores the description at the terminal node; **exact search** walks to it directly.
- **Prefix search** navigates to the prefix node, then **recursively enumerates** all words in its subtree.
- Manual **memory management** (malloc/free) throughout, with an animated, color-coded UI.

**Proudest of:** the **end-to-end polish** — a small but genuinely usable app, not just an algorithm.
**What I'd add:** **fuzzy (edit-distance) search** for typo tolerance.

## Run
```bash
gcc boogle_trie.cpp -o boogle && ./boogle
```
`C` · Trie · recursive prefix enumeration · manual memory management · ANSI UI
