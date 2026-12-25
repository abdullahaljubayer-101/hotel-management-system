# 🏨 Hotel Management System

<p>
  <img alt="C" src="https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white">
  <img alt="Terminal app" src="https://img.shields.io/badge/terminal_app-4A4A55?style=for-the-badge">
  <img alt="License: MIT" src="https://img.shields.io/badge/license-MIT-3FB950?style=for-the-badge">
</p>

A front desk program for an imaginary hotel called **Hotel Marvel**. Staff can log in, check guests in, check them out and see who is staying.

It's one of my early C projects, from 2022.

### 🔗 [Try the live demo](https://abdullahaljubayer-101.github.io/hotel-management-system/)

It runs in your browser, nothing to install. Log in with `manager` and `Manager@123`.

## 📸 Screenshots

| Login and menu | Check in |
| --- | --- |
| ![Login and menu](screenshots/login.png) | ![Checking in a guest](screenshots/check-in.png) |

![List of all guests](screenshots/guest-list.png)

## ✨ What it does

- 🔑 Staff login with a username and password
- 🛎️ Check in a guest with NID (national ID), name, phone number and dates
- 🚪 Check out a guest by NID
- 📒 Show all guests in a table
- ✅ Catches mistakes, like a wrong phone number, a date that doesn't exist or a guest who is already checked in
- 💾 Keeps the guest list in a text file, so it's still there next time

## 🚀 Run it on your computer

You need a C compiler like GCC.

```bash
git clone https://github.com/abdullahaljubayer-101/hotel-management-system.git
cd hotel-management-system
gcc src/main.c -o hotel
./hotel
```

| Username | Password |
| --- | --- |
| `manager` | `Manager@123` |
| `reception` | `Reception@123` |
| `nightdesk` | `Nightdesk@123` |

These are demo accounts, and all the guests in the sample file are made up.

## 📂 What's inside

```text
hotel-management-system/
├── src/main.c        # the whole program
├── data/guests.txt   # the guest list
├── web/              # puts the same program on a web page
└── screenshots/
```

## 🧠 What I practiced

- Structs, loops and menus
- Checking what the user types
- Saving, reading and removing records in a text file

## 📄 License

[MIT](LICENSE). You are free to use, change and share this code.

---

Made by **Abdullah Al Jubayer** · [GitHub](https://github.com/abdullahaljubayer-101) · [Portfolio](https://abdullahaljubayer.com)
