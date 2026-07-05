# Compass — Personal Finance App (HCI)

> A cross-platform **personal-finance app** taken from design to a working build: budgets, transactions,
> insights, and an in-app AI assistant. **Group project** (course project team, BINUS).
> **My role: the React Native app, the Firebase backend, and team coordination.**

## Overview
Compass helps users track spending, manage budgets, and understand their finances, with an **"Ask AI"**
assistant for natural-language questions. Built as an HCI course project that went from **low-fidelity
wireframes → high-fidelity Figma → a functional React Native app**.

## Design → app
```mermaid
flowchart LR
    A[Low-fidelity wireframes] --> B[High-fidelity Figma prototype]
    B --> C[React Native app · Expo + TypeScript]
    C --> D[(Firebase Auth + Firestore)]
    C --> E[Ask AI · Gemini via Cloudflare Worker]
    C --> F[i18n · EN / ID]
```
See `design/` for the low-fidelity wireframes (dashboard, budget, transactions, insights, profile, Ask AI).

## Features
- **Auth** (sign-in / sign-up / forgot-password) on Firebase, with cross-platform persistence adapters.
- **Dashboard, transactions, budgets, insights** backed by Firestore.
- **Ask AI** assistant — a Cloudflare Worker proxies Google Gemini with short per-user history.
- **Internationalization** (English / Indonesian) via a locale system.

Proudest: **the working app** — a real, usable build, not just mockups.

## Tech
`React Native (Expo)` · `TypeScript` · `Firebase (Auth + Firestore)` · `Cloudflare Workers` · `i18n`

## Run
```bash
cd app
pnpm install
# set EXPO_PUBLIC_FIREBASE_* env vars (see the app's env example)
pnpm start
```
> 🔒 All Firebase and Gemini keys are read from **environment variables** — none are committed to the repo.

## Credits
Built with a **course project team (BINUS)**. My contribution: the React Native app, Firebase backend, and coordination.
