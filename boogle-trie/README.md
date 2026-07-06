# Boogle — Slang Dictionary on a Trie

> A console **slang dictionary** built on a Trie — insert/update, exact lookup, and live prefix search —
> wrapped in a styled, keyboard-navigated ASCII interface. C.

## The problem
Any dictionary or search box needs **fast prefix lookup**: type a few letters and instantly see every word
beneath them. A hash map can't do that; a **Trie** can, in time proportional to the prefix length. Boogle
puts that to work on slang terms — with real prefix enumeration and an interface that's actually pleasant to
use, all in plain C.

## What it does
Store slang terms with their meanings, look them up exactly, update them, and — the interesting part —
**enumerate every word under a prefix** by walking the subtree. Navigation is a `getch()`-driven ASCII menu.

## How it works
- **Trie with 62 children per node** (`0-9`, `a-z`, `A-Z`) for case-sensitive alphanumeric keys.
- **Insert/update** stores the description at the terminal node; **exact search** walks straight to it.
- **Prefix search** navigates to the prefix node, then **recursively enumerates** all words in its subtree.
- Manual **memory management** (malloc/free) throughout, with an animated, color-coded UI.

**Proudest of:** the **end-to-end polish** — a small but genuinely usable tool, not just an algorithm.
**What I'd add:** **fuzzy (edit-distance) search** for typo tolerance.

## Run
```bash
gcc boogle_trie.cpp -o boogle && ./boogle
```
`C` · Trie · recursive prefix enumeration · manual memory management · ANSI UI
