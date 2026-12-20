# 🏥 Smart Health Appointment System

A console-based **healthcare appointment booking system** written in **C++11** using **Object-Oriented Programming**. Patients can register and book appointments, doctors can view their schedules, and an admin manages doctors and monitors system records. All data is stored permanently in plain text files.

![Language](https://img.shields.io/badge/language-C%2B%2B11-blue)
![Type](https://img.shields.io/badge/type-Console%20Application-lightgrey)
![Storage](https://img.shields.io/badge/storage-File%20Handling-green)
![Status](https://img.shields.io/badge/status-Completed-brightgreen)

---

## 📑 Table of Contents

- [About the Project](#-about-the-project)
- [Features](#-features)
- [OOP Concepts Used](#-oop-concepts-used)
- [Project Structure](#-project-structure)
- [Getting Started](#-getting-started)
- [Usage Guide](#-usage-guide)
- [Data Storage Format](#-data-storage-format)
- [Sample Output](#-sample-output)
- [Limitations and Future Scope](#-limitations-and-future-scope)
- [Team](#-team)
- [License](#-license)

---

## 📖 About the Project

Booking a doctor's appointment manually often causes double bookings, lost records and long waiting times. The **Smart Health Appointment System** solves this with a simple, menu-driven application that:

- lets patients register, log in, book and cancel appointments,
- prevents two active bookings for the same doctor, date and time slot,
- gives doctors a view of their scheduled appointments,
- gives the admin control over doctors and full visibility of all records,
- saves everything to text files so data is not lost when the program closes.

This project was developed as a **Project Based Learning (PBL)** assignment.

---

## ✨ Features

### 👤 Patient
- Register with name, age, phone, username and password
- Secure login with unique usernames
- View the list of available doctors
- Book an appointment (choose doctor, date and time slot)
- View personal appointment history
- Cancel an active appointment

### 🩺 Doctor
- Login with credentials created by the admin
- View own profile details
- View all appointments assigned to them

### 🛠️ Admin
- Login with admin credentials
- Add new doctors (name, specialization, username, password)
- View all doctors, patients and appointments

### ⚙️ System
- Automatic ID generation (`P001`, `D001`, `A001`)
- Double-booking prevention for the same doctor, date and time
- Cancelled appointments keep their record and free the slot
- Input validation for menu choices and empty fields
- Protection against the `|` file separator breaking saved records
- Persistent storage using file handling

---

## 🧠 OOP Concepts Used

| Concept | Where it is used |
|---|---|
| **Encapsulation** | Data members of `User`, `Patient`, `Doctor` and `Appointment` are `private`/`protected` and accessed through getters |
| **Inheritance** | `Patient` and `Doctor` inherit from the base class `User` |
| **Abstraction** | `User` is an abstract class with the pure virtual function `displayDetails()` |
| **Polymorphism** | `displayUser(const User&)` calls the correct `displayDetails()` at runtime through a base-class reference |
| **Constructors / Destructors** | Parameterized and default constructors, plus a virtual destructor in `User` |
| **File Handling** | `ifstream` / `ofstream` used to load and save records |

### Class Overview

```
            User  (abstract)
           /      \
      Patient    Doctor

      Appointment  (stores booking details and status)
```

---

## 📂 Project Structure

```
Smart-Health-Appointment-System/
│
├── main.cpp            # Complete source code (single file)
├── README.md           # Project documentation
├── .gitignore          # Ignores compiled files and runtime data
│
└── (generated at runtime)
    ├── patients.txt
    ├── doctors.txt
    └── appointments.txt
```

> The three `.txt` files are created automatically when you run the program and add data. Keep them in the same folder as the executable.

---

## 🚀 Getting Started

### Prerequisites

- A C++ compiler that supports **C++11** or later (GCC / g++, Clang, or MSVC)
- Any terminal or IDE (Code::Blocks, Dev-C++, VS Code, etc.)

### Clone the Repository

```bash
git clone https://github.com/syedhaiderali876/Smart-Health-Appointment-System.git
cd Smart-Health-Appointment-System
```

### Compile

```bash
g++ -std=c++11 main.cpp -o smart_health
```

### Run

**Linux / macOS**
```bash
./smart_health
```

**Windows**
```bash
smart_health.exe
```

---

## 🕹️ Usage Guide

On start you will see the main menu:

```
1. Patient
2. Doctor
3. Admin
4. Exit
```

**Recommended first run**

1. Choose **Admin** and log in with the demo credentials below.
2. Add one or more doctors.
3. Go back and choose **Patient → Register** to create a patient account.
4. Log in as the patient and **book an appointment**.
5. Log in as the doctor to see the scheduled appointment.
6. Choose **Exit** from the main menu so all data is saved.

### 🔑 Demo Admin Credentials

| Username | Password |
|---|---|
| `admin` | `admin123` |

### 🕒 Available Time Slots

`10:00 AM` · `11:00 AM` · `02:00 PM` · `03:00 PM`

---

## 💾 Data Storage Format

Each record is stored on one line, with fields separated by the `|` character.

**patients.txt**
```
ID|Name|Age|Phone|Username|Password
P001|Rahul Sharma|21|9876543210|rahul21|pass123
```

**doctors.txt**
```
ID|Name|Specialization|Username|Password
D001|Anita Verma|Cardiologist|anita_v|doc123
```

**appointments.txt**
```
AppointmentID|PatientID|DoctorID|Date|Time|Status
A001|P001|D001|25-12-2026|10:00 AM|Booked
```

---

## 🖥️ Sample Output

```
===============================================
        SMART HEALTH APPOINTMENT SYSTEM
===============================================

=============== MAIN MENU ===============
1. Patient
2. Doctor
3. Admin
4. Exit
Select your role: 1

========== PATIENT MENU ==========
1. Register
2. Login
3. Back to main menu
```

*(You can replace this section with real screenshots of your program. Add them to a `screenshots/` folder and link them here.)*

---

## ⚠️ Limitations and Future Scope

**Current limitations**
- Passwords are stored in plain text (acceptable for a college demo only)
- Admin credentials are hard-coded
- Date format (`DD-MM-YYYY`) is not strictly validated
- Console-only interface

**Planned improvements**
- [ ] Password hashing for secure storage
- [ ] Strict date validation and blocking past dates
- [ ] Doctor availability and custom time slots
- [ ] Search doctors by specialization
- [ ] Appointment rescheduling
- [ ] Split the code into multiple header/source files
- [ ] Database integration (SQLite / MySQL)
- [ ] GUI or web-based front end

---

## 👥 Team

| Name | Role |
|---|---|
| **Syed Haider Ali** | Patient Module |
| **Lakshya Pandey** | Doctor Module |
| **Paras Bora** | Appointment Module |
| **Vandana Papnoi** | Admin and System Integration |

---

## 📜 License

This project is created for educational purposes. You may use it under the [MIT License](LICENSE).

---

⭐ If you found this project useful, consider giving it a star on GitHub!
