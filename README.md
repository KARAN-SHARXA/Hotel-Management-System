# 🏨 Hotel Management System
### A Complete C++ OOP Project

![C++](https://img.shields.io/badge/C++-17-blue?style=flat-square&logo=c%2B%2B)
![OOP](https://img.shields.io/badge/OOP-11%20Concepts-green?style=flat-square)
![File Handling](https://img.shields.io/badge/File%20Handling-Enabled-orange?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20Mac-lightgrey?style=flat-square)
![License](https://img.shields.io/badge/License-MIT-yellow?style=flat-square)

---

## 📌 About the Project

A fully functional **Hotel Management System** built in **C++** that demonstrates all core **Object-Oriented Programming** concepts. The system supports guest management, room booking, check-in/check-out, automatic invoice generation with GST, and persistent data storage using file handling.

---

## ✨ Features

- 🛏️ **Room Management** — Standard, Deluxe, and Suite rooms across multiple floors
- 👤 **Guest Registry** — Add, view, and search guests
- 📋 **Booking System** — Check-in and check-out with booking ID tracking
- 🧾 **Invoice Generation** — Auto-calculated room charge, 10% service charge, 18% GST
- 💾 **File Handling** — Guests, bookings, and invoices saved/loaded from `.txt` files
- 👨‍💼 **Staff & Manager** — Staff directory with multilevel role hierarchy
- 📊 **Hotel Summary** — Live occupancy stats and total revenue

---

## 🧠 OOP Concepts Covered

| # | Concept | Where Used |
|---|---------|-----------|
| 1 | **Classes & Objects** | `Guest`, `Room`, `Booking`, `Invoice`, `Hotel` |
| 2 | **Encapsulation** | All data members are `private`/`protected` with getters |
| 3 | **Abstraction** | `Person` and `Room` — pure virtual functions |
| 4 | **Single Inheritance** | `Guest → Person`, `Staff → Person` |
| 5 | **Multilevel Inheritance** | `Manager → Staff → Person` |
| 6 | **Polymorphism** | `calcCost()` overridden differently in each room type |
| 7 | **Operator Overloading** | `Invoice + Invoice`, `operator<<` for printing, `operator==` |
| 8 | **Friend Function** | `showStats()` accesses private Hotel members |
| 9 | **Static Members** | `Hotel::totalHotels`, `Booking::counter` |
| 10 | **Templates** | `Registry<T>` — generic list for Guests, Staff |
| 11 | **Exception Handling** | `GuestNotFound`, `RoomUnavailable`, `HotelException` |
| 12 | **File Handling** | `guests.txt`, `bookings.txt`, `invoices.txt` |

---

## 🗂️ Class Hierarchy

```
Person  (Abstract)
├── Guest
└── Staff
    └── Manager

Room  (Abstract)
├── StandardRoom   → calcCost = days × 1500
├── DeluxeRoom     → calcCost = days × 3000 × 1.1
└── SuiteRoom      → calcCost = days × 8000 + 500/day

Registry<T>        (Template)
Hotel              (Static + Friend)
Booking            (Static counter)
Invoice            (Operator overloading)
```

---

## 🏗️ Project Structure

```
Hotel-Management-System/
│
├── HMS.cpp              ← Main source file (all code)
├── guests.txt           ← Auto-generated: guest data
├── bookings.txt         ← Auto-generated: booking records
├── invoices.txt         ← Auto-generated: invoice records
├── output/
│   └── HMS.exe          ← Compiled executable (Windows)
└── README.md
```

---

## 🚀 Getting Started

### Prerequisites
- **g++** compiler (MinGW on Windows / g++ on Linux/Mac)
- **VS Code** with C/C++ extension *(optional)*

### Compile & Run

**Windows (Command Prompt / PowerShell):**
```bash
g++ -Wall -Wextra -g3 HMS.cpp -o output/HMS.exe
output\HMS.exe
```

**Linux / Mac:**
```bash
g++ -Wall -Wextra -g3 HMS.cpp -o HMS.out
./HMS.out
```

**VS Code:**
Press `Ctrl + Shift + B` to build using the configured task.

---

## 🖥️ Menu Options

```
==========================================
     HOTEL MANAGEMENT SYSTEM
==========================================
  1.  Show all rooms
  2.  Show available rooms
  3.  Add guest
  4.  Show all guests
  5.  Check-in
  6.  Check-out
  7.  Show bookings
  8.  Show invoices
  9.  Hotel summary
  10. Save all data to files
  11. Internal stats (friend function)
  0.  Exit
------------------------------------------
```

---

## 📄 Sample Invoice Output

```
---------------------------------------------
            INVOICE
---------------------------------------------
Invoice ID:       INV101
Guest:            Rajesh Kumar
Room No:          201
Room Type:        Deluxe
Days:             3
---------------------------------------------
           Room Charge:  Rs.9900.00
           Service(10%): Rs.990.00
           GST(18%):     Rs.1960.20
---------------------------------------------
           TOTAL:        Rs.12850.20
---------------------------------------------
```

---

## 💾 File Handling

Data is automatically saved and loaded between sessions:

| File | Contents |
|------|----------|
| `guests.txt` | ID, name, phone, address, total stays |
| `bookings.txt` | Booking ID, guest, room, days, cost, status |
| `invoices.txt` | Invoice ID, guest, room, charges, total |

> Guests are **auto-loaded on startup**. All files are **auto-saved on exit**.

---

## 📐 Room Pricing

| Room Type | Floor | Rate/Night | Special |
|-----------|-------|-----------|---------|
| Standard | 1 | Rs. 1,500 | — |
| Deluxe | 2 | Rs. 3,000 | +10% premium |
| Suite | 3 | Rs. 8,000 | +Rs. 500/day service |

---

## 👨‍💻 Author

**Karan**
- 📍 Ludhiana, Punjab
- 🎓 C++ OOP Project

---

## 📜 License

This project is open source and available under the [MIT License](LICENSE).

---

> ⭐ If you found this project helpful, please give it a star!# Hotel-Management-System
