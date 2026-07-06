# Numerical Modeling & Production Forecasting

> An IEEE-style scientific-computing paper: a numerical framework forecasting production trends and
> warehouse-capacity needs for a manufacturer, using classical numerical methods. **Solo** · Python.

## Summary
Using ~144 months of production data, the paper fits a **non-linear exponential regression** model, then
applies **numerical differentiation and integration** (Simpson's rule) to characterize growth and cumulative
output, a **Taylor-series** approximation for an efficient surrogate, and **root-finding** to predict when
production breaches the warehouse capacity — providing a data-driven basis for infrastructure planning.

Proudest: the **scientific writing** — a rigorous, reproducible numerical-methods write-up.

## Contents
- `paper-cover.png` — cover of the paper (full write-up available on request).
- Reproducible Colab notebook: https://bit.ly/FrederickAllensiusAOLScicom

`Python` · exponential regression · Taylor series · Simpson's rule · root-finding
