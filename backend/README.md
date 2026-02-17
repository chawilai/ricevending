# Smart Grain Vending Machine - Cloud Function (Backend)

This is a **Firebase Cloud Functions** project (Node.js) to handle LINE LIFF logic, user credits, and machine commands.

## 🚀 Features
- **Webhook:** Handle LINE Messaging API events (User follow/text).
- **API:** Check balance, process payment, top-up.
- **Database:** Firebase Realtime Database (User credits, Machine status).
- **Security:** Verify LIFF ID Token.

## 📦 Tech Stack
- **Runtime:** Node.js 18+
- **Database:** Firebase Realtime Database
- **Hosting:** Firebase Hosting (for LIFF frontend)

## 🛠️ Setup
1. `npm install`
2. `firebase login`
3. `firebase init` (Select Functions & Database & Hosting)
4. Set LINE Channel Secret & Access Token via `firebase functions:config:set`

## 📂 API Endpoints
- `POST /api/payment/confirm` - Deduct credit & command machine.
- `GET /api/user/balance` - Check current credit.
- `POST /api/user/topup` - (Admin/System) Add credit.

## 🛡️ Security Note
- Always validate `liffIdToken` on backend to prevent user spoofing.
- Transaction (`txn_id`) must have short TTL (5 mins).
