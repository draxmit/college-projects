# Phone Addiction Level Prediction

> Predict a person's **smartphone-addiction level** from their usage and wellbeing signals, using a tuned,
> stacked gradient-boosting ensemble. **Solo** · BINUS Machine Learning coursework.

## The story
The brief was a regression problem, but the interesting part wasn't the model — it was the *features*. Raw
usage counts barely correlate with addiction; the signal lives in **ratios and interactions** (how usage
trades off against sleep, how often you check per waking hour). So I spent most of the effort engineering
those, then let a disciplined ensemble do the rest — and validated it carefully enough to trust the numbers.

## Problem
Given behavioral features — daily usage hours, sleep, anxiety/depression scores, screen time before bed,
phone checks per day, app-category time — predict the continuous target `Addiction_Level`.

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
  checks-per-hour, late-screen ratio, apps-per-hour — plus log transforms for skew. I also pruned
  near-duplicate/leaky columns (e.g. weekly vs. daily app counts) that would inflate scores.
- **Modeling:** Optuna-tuned XGBoost, LightGBM, and CatBoost, then **stacked** with a Ridge meta-learner.
- **What I'm proudest of:** the **clean, rigorous evaluation** — the score is one I'd actually defend.

## Result
CatBoost was the best single model (**R² = 0.947**, RMSE = 0.362); the **stacked** model gave the lowest
test **MAE = 0.127**. The strongest predictors were the engineered `usage_to_sleep_ratio`, daily apps used,
and phone checks per day — i.e. the ratios, not the raw counts.

**What I'd improve:** validate on a larger, real-world dataset — the current data is clean and modest, so
the headline metrics are optimistic.

## Tech
`Python` · `scikit-learn` · `XGBoost` · `LightGBM` · `CatBoost` · `Optuna` · `pandas` · `seaborn`

## Run
```bash
pip install scikit-learn xgboost lightgbm catboost optuna pandas seaborn
jupyter notebook phone_addiction_ml.ipynb   # uses Phone_Addiction.csv
```
