# Epilepsy Type Classification — Bayesian Logistic Regression

> Classify epilepsy type (Focal vs. Generalized) with **Bayesian logistic regression** (JAGS/MCMC),
> benchmarked against a frequentist GLM. **Group project** (course project team, BINUS) · R.

## Problem
Predict epilepsy type from 30+ clinical features (age, seizure duration/frequency, EEG/MRI/CT findings,
medication status, …), and — more interestingly — compare a full Bayesian treatment against a classical GLM.

## Approach
```mermaid
flowchart LR
    A[Clinical data] --> B[Preprocess<br/>outliers, imputation, one-hot, z-score]
    B --> C[3 JAGS models<br/>Normal · Laplace/LASSO · Wide priors]
    C --> D[MCMC · 3 chains<br/>burn-in + posterior]
    D --> E[Model comparison<br/>DIC · WAIC · LOO-CV]
    D --> F[Diagnostics<br/>trace, density, PPC]
    E & F --> G[ROC-AUC vs frequentist GLM]
```
- Three priors — **Normal, Laplace (LASSO), Wide** — via **JAGS** MCMC (3 chains).
- Model selection with **DIC / WAIC / LOO-CV**; posterior predictive checks and trace diagnostics.
- Proudest: the **Bayesian-vs-frequentist** comparison. Hardest: **MCMC convergence**. Improve: more features/data.

## Result
All Bayesian models and the frequentist GLM reached comparable performance, compared via ROC-AUC — with the
Bayesian framing adding calibrated uncertainty and LASSO-style shrinkage.

## Tech
`R` · `rjags` · `coda` · `loo` · `pROC` · `caret` · `tidyverse`

## Run
Requires [JAGS](https://mcmc-jags.sourceforge.io/) + R. Knit `epilepsy_bayesian.Rmd` (uses `epilepsyDirty.csv`).

## Paper
`paper-cover.png` — cover of the written paper (full report available on request).

## Credits
Built with a **course project team (BINUS)**.
