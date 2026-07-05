# Boogle — Slang Dictionary (Trie)

> A console **slang dictionary** built on a Trie, with insert/update, exact lookup, and prefix search,
> wrapped in a styled ASCII UI. **Solo** · C.

## Highlights
- **Trie** with 62 children per node (`0-9`, `a-z`, `A-Z`) for case-sensitive alphanumeric keys.
- Insert/update, exact-match search, and **prefix search** (recursively enumerates all words under a prefix).
- Interactive `getch()` menu with W/S navigation and an animated ASCII interface.

Proudest: **end-to-end polish** — a small but complete, genuinely usable app. Would improve: **fuzzy
(edit-distance) search** for typo tolerance.

## Run
```bash
gcc boogle_trie.cpp -o boogle && ./boogle
```
`C` · Trie · prefix enumeration
