# Micro-hydro LED System — Basic RLC Rectifier Design

> An IEEE-style computational-physics paper: designing and simulating a basic **RLC rectifier** that
> converts a 5 V / 20 Hz micro-hydro AC source into stable DC to drive three parallel LEDs. **Solo** · Python.

## Summary
A micro-hydro generator outputs low-voltage AC that cannot directly and stably light LEDs. The paper derives
a diode **rectifier + LC filter + reservoir capacitor** design, then validates it with a **Python Power
Electronics (PPE)** simulation — analyzing ripple, overshoot, and steady-state behavior, and confirming the
LEDs receive stable DC below their safe limits.

Proudest: the **scientific writing** — framing an engineering design problem as a clean, formal paper.

## Contents
- `microhydro_rectifier_paper.pdf` — full paper (methods, derivations, PPE simulation, results).

`Python (Python Power Electronics)` · rectifier design · ripple analysis · IEEE-style paper
