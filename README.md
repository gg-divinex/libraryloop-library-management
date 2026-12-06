# 📚 LibraryLoop – Library Book Issue and Fine Tracker

A console-based Library Management System developed using **C Programming**.

## 📌 Project Overview

LibraryLoop is a menu-driven application designed to simplify basic library operations. It helps manage books, track issued books, process returns, calculate late fines and generate overdue reports.

## ✨ Features

- Add new books
- View all available books
- Search books using Book ID
- Issue books to members
- Return books and calculate late fines automatically
- Generate issued books and overdue reports
- Validate dates, including leap years
- Prevent duplicate book IDs and issuing unavailable copies

## 🛠️ Technologies Used

- **Programming Language:** C
- **Compiler:** GCC
- **Editor/IDE:** VS Code / Code::Blocks

## 🧠 C Concepts Implemented

- Structures
- Arrays
- Functions
- Pointers
- Loops
- Conditional Statements
- String Handling

## ⚙️ How to Run

1. Clone this repository:

   ```bash
   git clone https://github.com/gg-divinex/libraryloop-library-management.git
   ```

2. Open the project folder.

3. Compile the C program:

   ```bash
   gcc libraryloop.c -o libraryloop
   ```

4. Run the program:

   ```bash
   ./libraryloop
   ```

   On Windows:

   ```bash
   libraryloop.exe
   ```

## 💰 Fine Calculation

- Loan period: 14 days
- Fine: ₹2 per day after the due date
- No fine for returns within 14 days.

**Formula:**

Fine = (Days Held − 14) × ₹2

## 📂 Project Files

| File | Description |
|---|---|
| `libraryloop.c` | Main C source code |
| `DIVYAA LibraryLoop_Mini_Project.pdf` | Mini project report |
| `README.md` | Project documentation |

## ⚠️ Limitations

- Records are stored only during program execution.
- Maximum 100 books and 200 issue records.
- No database or graphical interface.

## 🔮 Future Enhancements

- Permanent storage using file handling.
- Member registration.
- Book reservation and renewal.
- Monthly fine reports.

## 👩‍💻 Developer

**Divyaa**  
B.E. Computer Science and Engineering (AI & ML)  
St. Joseph's College of Engineering

---

*Developed as a Mini Project for Programming in C (CS25C01).* 
