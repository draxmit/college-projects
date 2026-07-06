# COVID-19 Indonesia — Data Mining & Visualization

> Turn Indonesia's messy regional COVID-19 time-series into a clear public-health story, framed around
> **SDG 3 (Good Health & Well-Being)**. **Group project** (course project team, BINUS) · R.

## The story
A pandemic dataset is easy to plot and hard to *explain*. Our goal wasn't another case-count chart — it was
a narrative a non-expert could follow: when did each variant arrive, how did it bend the curves, and which
regions carried the weight? That meant serious cleaning first, then visuals designed to *tell*, ending in a
single infographic that lands the message.

## Problem
From regional time-series (cases, deaths, recoveries, active cases, island, growth factor, population
density), build an honest, readable account of Indonesia's pandemic.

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
- **What I'm proudest of:** the **SDG storytelling framing** — every chart earns its place in the argument,
  and it resolves into a polished infographic.

## Result
A coherent, reproducible public-health narrative tying data cleaning → analysis → a single communicative
infographic. **What I'd add:** vaccination, mobility, and policy data for richer context.

## Tech
`R` · `tidyverse` · `ggplot2` · `ggrepel` · `ggnewscale`

## Files
`covid19_analysis.Rmd` · `covid19_indonesia_clean.csv`

## Credits
Built with a **course project team (BINUS)**.
