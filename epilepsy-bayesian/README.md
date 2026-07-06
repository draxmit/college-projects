# Epilepsy Type Classification — Bayesian vs. Frequentist

> Classify epilepsy type (Focal vs. Generalized) with **Bayesian logistic regression** (JAGS/MCMC), and
> put it head-to-head with a classical frequentist GLM. **Group project** (course project team, BINUS) · R.

## The story
Most classification coursework stops at "which model scores higher." We wanted the more honest question:
when a Bayesian and a frequentist model reach the *same* accuracy, what does the Bayesian view actually buy
you? So we built the full Bayesian machinery — priors, MCMC, convergence diagnostics, model comparison —
and compared it, like-for-like, against a GLM. The answer: comparable accuracy, but calibrated uncertainty
and built-in feature shrinkage the GLM can't give you.

## Problem
Predict epilepsy type from 30+ clinical features (age, seizure duration/frequency, EEG/MRI/CT findings,
medication status, …) — and characterize *how confident* the model is, not just its point prediction.

## Approach
```mermaid
flowchart LR
    A[Clinical data] --> B[Preprocess<br/>outliers · imputation · one-hot · z-score]
    B --> C[Three JAGS models<br/>Normal · Laplace/LASSO · Wide priors]
    C --> D[MCMC · 3 chains<br/>adaptation + burn-in + posterior]
    D --> E[Model comparison<br/>DIC · WAIC · LOO-CV]
    D --> F[Diagnostics<br/>trace · density · posterior predictive checks]
    E & F --> G[ROC-AUC vs. frequentist GLM]
```
- **Three priors** — **Normal**, **Laplace (LASSO)** for shrinkage, and a **Wide** weakly-informative prior —
  each fit via **JAGS** with 3 MCMC chains.
- **Rigorous selection:** compared models with **DIC, WAIC, and LOO-CV**, backed by trace plots, posterior
  densities, and posterior predictive checks.
- **The comparison that mattered:** benchmarked every Bayesian model against a frequentist GLM on ROC-AUC.
- **Hardest part:** getting the **MCMC chains to converge** cleanly — tuning adaptation/burn-in and checking
  R-hat before trusting anything downstream.

## Result
All Bayesian models and the frequentist GLM reached **comparable classification performance** (compared via
ROC-AUC) — the point being that the Bayesian framing adds calibrated uncertainty and LASSO-style shrinkage
at no accuracy cost. **What I'd improve:** more clinical features and a larger cohort.

## Paper
`paper-cover.png` — cover of the written paper (full report available on request).

## Tech
`R` · `rjags` · `coda` · `loo` · `pROC` · `caret` · `tidyverse`

## Run
Requires [JAGS](https://mcmc-jags.sourceforge.io/) + R. Knit `epilepsy_bayesian.Rmd` (uses `epilepsyDirty.csv`).

## Credits
Built with a **course project team (BINUS)**.
