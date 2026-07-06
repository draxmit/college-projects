# COVID-19 Indonesia — Data Mining & Visualization

> Turn Indonesia's messy regional COVID-19 time-series into a clear public-health story, framed around
> **SDG 3 (Good Health & Well-Being)**. R.

## The problem
A pandemic generates mountains of regional data that are easy to plot and genuinely hard to *explain*. Case
counts alone don't tell you much; the real questions are human ones — when did each variant arrive, how did
it bend the curves, and which regions carried the weight? Answering them means serious cleaning first, then
visuals designed to *communicate*, ending in a single infographic a non-expert can read at a glance.

## Approach
```mermaid
flowchart LR
    A[Regional COVID data] --> B[Clean & impute<br/>missing islands · negative actives · density bins · dedup]
    B --> C[Trends over time<br/>+ COVID variant-appearance timelines overlaid]
    B --> D[By island & population density]
    B --> E[Growth-factor analysis]
    C & D & E --> F[Infographic poster]
```
- **Preprocessing:** removed rows with missing islands, corrected negative active-case values, median-imputed
  growth factor, binned population density, and deduplicated.
- **Storytelling visuals:** case/death/recovery trends with **COVID variant appearance timelines** overlaid,
  breakdowns by island and density, and growth-factor analysis over time.
- **What I'm proudest of:** the **storytelling framing** — every chart earns its place in the argument, and
  it resolves into a polished infographic.

## Result
A coherent, reproducible public-health narrative tying data cleaning → analysis → a single communicative
infographic. **What I'd add:** vaccination, mobility, and policy data for richer context.

## Tech
`R` · `tidyverse` · `ggplot2` · `ggrepel` · `ggnewscale`

## Files
`covid19_analysis.Rmd` · `covid19_indonesia_clean.csv`

## Credits
Built collaboratively with a small team.
