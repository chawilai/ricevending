# Smart Grain Vending Machine - LIFF Frontend

This is a **LINE LIFF Mini App** (Single Page App - SPA).

## 🚀 Purpose
- Display dynamic product info (based on QR parameters).
- Show user balance & prompt to confirm payment.
- Handle Top-up UI (PromptPay QR).

## 📦 Tech Stack
- **Framework:** Vue.js 3 / Svelte (Keep it light!)
- **UI:** TailwindCSS
- **SDK:** `@line/liff` (v2.22+)

## 🛠️ Build & Deploy
1. `npm install`
2. `npm run build`
3. `firebase deploy --only hosting`

## 🔗 LIFF Configuration
- **Base URL:** `https://your-firebase-project.web.app` (Set in LINE Developers Console)
- **Scopes:** `profile`, `openid` (Required for user identification)
- **LIFF ID:** Add to `.env` or `main.js`

## 🎨 User Flow
1. User scans QR at machine.
2. LIFF opens (`?action=pay&machine=M001&slot=A1`).
3. App fetches product details & user balance.
4. **If balance >= price:** Show [Pay Now] button.
5. **If balance < price:** Show [Top Up] button -> PromptPay QR.
6. On success -> Backend triggers machine dispense -> Close LIFF.
