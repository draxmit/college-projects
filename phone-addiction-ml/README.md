# Phone Addiction Level Prediction

> Predict a continuous smartphone-**addiction level** from usage/behavioral features using a tuned,
> stacked gradient-boosting ensemble. **Solo** · BINUS Machine Learning coursework.

## Problem
Regress `Addiction_Level` from features like daily usage hours, sleep, anxiety/depression scores, screen
time before bed, phone checks per day, and app-category time.

## Approach
```mermaid
flowchart LR
    A[Raw features] --> B[Feature engineering<br/>usage-to-sleep, checks/hr, late-screen, apps/hr; log transforms]
    B --> C[Drop duplicate/leaky cols]
    C --> D[XGBoost]
    C --> E[LightGBM]
    C --> F[CatBoost]
    D & E & F --> G[Stacking · Ridge meta-learner]
    G --> H[Addiction level]
```
- **Feature engineering** *(the hardest part)*: interaction ratios (usage-to-sleep, checks-per-hour,
  late-screen ratio, apps-per-hour) and log transforms for skew; removed duplicate/leaky columns.
- **Optuna-tuned** XGBoost, LightGBM, CatBoost; **stacked** with a Ridge meta-learner.
- Proudest: **rigorous, clean evaluation**. Would improve: validate on larger, real-world data.

## Result
CatBoost best individual (**R² = 0.947**, RMSE = 0.362); the stacked model achieved the lowest test
**MAE = 0.127**. Top drivers: usage-to-sleep ratio, apps used daily, phone checks per day.

## Tech
`Python` · `scikit-learn` · `XGBoost` · `LightGBM` · `CatBoost` · `Optuna` · `pandas` · `seaborn`

## Run
```bash
pip install scikit-learn xgboost lightgbm catboost optuna pandas seaborn
jupyter notebook phone_addiction_ml.ipynb   # uses Phone_Addiction.csv
```
