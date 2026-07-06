# Property Data Sorter

> A menu-driven console app to sort, search, and export a property-listings dataset — with the sorting and
> searching written from scratch. **Solo** · C.

## The story
The assignment wanted "sort and search some data." The easy path is one hard-coded sort; I built the
*general* version instead. Using **function-pointer comparators**, a single merge-sort routine can order the
listings by *any* column, ascending or descending — the same idea C's own `qsort` uses. That one design
choice turned a one-off exercise into a small, reusable engine.

## What it does
Load property listings (location, city, price, rooms, bathrooms, car parks, type, furnishing) from CSV;
sort by any column in either direction; binary-search the sorted data; and export the result to a new CSV —
all from a tidy console menu.

## How it works
- **Merge sort** with **function-pointer comparators** — one generic routine sorts by any field, asc/desc,
  by swapping the comparison function rather than duplicating code.
- **Binary search** over the sorted array (returns the leftmost match so multi-result queries work).
- CSV parsing into an array of structs at startup, and CSV export of sorted/filtered results.

**Proudest of:** the **function-pointer comparator** design — generic, reusable, and the "real" way to do it.
**What I'd add:** benchmark on large datasets and add more algorithms (quicksort/heapsort) with a complexity
comparison.

## Run
```bash
gcc property_sorter.c -o sorter && ./sorter    # uses sample_input.csv
```
`C` · merge sort · binary search · function pointers · CSV I/O
