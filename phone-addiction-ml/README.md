# Phone Addiction Level Prediction

> Estimate a person's **smartphone-addiction level** from their usage and wellbeing signals, using a
> tuned, stacked gradient-boosting ensemble.

## The problem
As screens have moved to the center of daily life, "phone addiction" has grown from a fringe worry into a
measurable behavioral-health concern — linked to lost sleep, higher anxiety, and eroded focus, and it tends
to intensify with heavier, habitual use. The question here: can a model estimate *how* addicted someone is
from their usage patterns — and, more usefully, *which* behaviors actually drive it?

The interesting part isn't the model, it's the **features**. Raw usage counts barely correlate with
addiction; the signal lives in **ratios and interactions** — how usage trades off against sleep, how often
someone checks per waking hour.

## Approach
```mermaid
flowchart LR
    A[Raw features] --> B[Feature engineering<br/>usage-to-sleep · checks/hr · late-screen · apps/hr · log transforms]
    B --> C[Remove duplicate / leaky columns]
    C --> D[XGBoost]
    C --> E[LightGBM]
    C --> F[CatBoost]
    D & E & F --> G[Stacking · Ridge meta-learner]
    G --> H[Addiction level]
```
- **Feature engineering (the hardest and most valuable part):** interaction ratios — usage-to-sleep,
  checks-per-hour, late-screen ratio, apps-per-hour — plus log transforms for skew. Near-duplicate/leaky
  columns (e.g. weekly vs. daily app counts) were pruned to avoid inflated scores.
- **Modeling:** Optuna-tuned XGBoost, LightGBM, and CatBoost, then **stacked** with a Ridge meta-learner.
- **What I'm proudest of:** the **clean, rigorous evaluation** — a score worth defending.

## Result
CatBoost was the best single model (**R² = 0.947**, RMSE = 0.362); the **stacked** model gave the lowest
test **MAE = 0.127**. The strongest predictors were the engineered `usage_to_sleep_ratio`, daily apps used,
and phone checks per day — the ratios, not the raw counts.

**What I'd improve:** validate on a larger, real-world dataset — the current data is clean and modest, so
the headline metrics are optimistic.

## Tech
`Python` · `scikit-learn` · `XGBoost` · `LightGBM` · `CatBoost` · `Optuna` · `pandas` · `seaborn`

## Run
```bash
pip install scikit-learn xgboost lightgbm catboost optuna pandas seaborn
jupyter notebook phone_addiction_ml.ipynb   # uses Phone_Addiction.csv
```
