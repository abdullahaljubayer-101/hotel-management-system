# 🏨 Hotel Management System

![C](https://img.shields.io/badge/Language-C-00599C?style=flat-square&logo=c&logoColor=white)
![Type](https://img.shields.io/badge/Type-CLI-lightgrey?style=flat-square)

A console-based hotel front desk system for an imaginary hotel called **Hotel Marvel**. Staff log in, check guests in and out, and view all guest records. Everything is saved in a plain text file.

It's an early C project of mine (2022), where I put login, menus, input validation and file handling together in one program.

---

## ✨ Features

- 🔑 **Staff login** with username and password
- 🛎️ **Check in** a guest with NID, name, phone number and check-in/checkout dates
- 🚪 **Check out** a guest
- 📒 **Display all guests** in a neat table
- ✅ **Input validation**: NID must be 10 digits, phone number must be 11 digits, name max 20 characters
- 💾 Guest data is stored in `userData.txt`

## 🚀 Run it

```bash
gcc main.c -o hotel
./hotel
```

### Demo login

The staff accounts are hardcoded in `main.c` for demo purposes:

| Username    | Password        |
| ----------- | --------------- |
| `nazmul`    | `Nazmul@123`    |
| `mubasshir` | `Mubasshir@123` |
| `mostafa`   | `Mostafa@123`   |

After logging in you'll see:

```text
=====Hotel Marvel=====

Enter 1 for Check in.
Enter 2 for Checkout.
Enter 3 to Display all the Guest's Data.
Enter 4 Logout.
```

## 🧠 What I practiced

- `struct`s for user accounts
- Menu-driven program flow with loops
- Validating user input
- Appending and reading records from a text file

---

Made by **Abdullah Al Jubayer** · [GitHub](https://github.com/abdullahaljubayer-101) · [Portfolio](https://abdullahaljubayer.com)
