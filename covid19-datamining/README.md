# COVID-19 Indonesia — Data Mining & Visualization

> Exploratory analysis and visualization of Indonesia's COVID-19 case data, framed around
> **SDG 3 (Good Health & Well-Being)**. **Group project** (course project team, BINUS) · R.

## Problem
Turn regional COVID-19 time-series (cases, deaths, recoveries, active cases, island, growth factor,
population density) into a clear public-health story.

## Approach
```mermaid
flowchart LR
    A[Regional COVID data] --> B[Clean & impute<br/>missing islands, negative actives, density bins]
    B --> C[Trends over time<br/>+ variant-appearance timelines]
    B --> D[By island & density]
    B --> E[Growth-factor analysis]
    C & D & E --> F[Infographic poster]
```
- Preprocessing: removed missing-island rows, fixed negative active cases, median-imputed growth factor,
  binned population density.
- Visuals: case/death/recovery trends with **COVID variant appearance timelines** overlaid; island and
  density breakdowns; growth-factor analysis; a polished **infographic**.
- Proudest: the **SDG storytelling framing**. Would improve: add vaccination / mobility / policy data.

## Tech
`R` · `tidyverse` · `ggplot2` · `ggrepel` · `ggnewscale`

## Files
`covid19_analysis.Rmd` · `covid19_indonesia_clean.csv` · `infographic.png`

## Credits
Built with a **course project team (BINUS)**.
