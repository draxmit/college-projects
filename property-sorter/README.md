# Property Data Sorter

> A menu-driven console app to sort, search, and export a property-listings dataset, with sorting/searching
> implemented from scratch. **Solo** · C.

## Highlights
- **Merge sort** with **function-pointer comparators** — sort by any column, ascending or descending,
  from a single generic routine.
- **Binary search** on the sorted data (finds the leftmost match for multi-result queries).
- Loads structs from CSV and exports sorted/filtered results to a new CSV.

Proudest: the **function-pointer comparator** design (generic, reusable sorting). Would improve:
benchmark on large datasets and add more algorithms (quicksort/heapsort) with a complexity comparison.

## Run
```bash
gcc property_sorter.c -o sorter && ./sorter    # uses sample_input.csv
```
`C` · merge sort · binary search · function pointers
