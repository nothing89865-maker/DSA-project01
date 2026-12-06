#  Railway Reservation & Waiting List System

A console-based Railway Reservation System developed in **C programming language** using Data Structures and Algorithms (DSA).

This project manages railway ticket bookings, cancellations, confirmed passengers, available seats, and waiting lists using Queue, Circular Queue, and Linked List.

## Project Information

- **Project Name:** Railway Reservation & Waiting List System
- **Language:** C
- **Project Type:** DSA Project
- **IDE:** Dev-C++ / VS Code

## Objectives

- Implement ticket booking and cancellation.
- Generate unique PNR numbers.
- Manage confirmed passenger records.
- Maintain a waiting list using FIFO.
- Manage available seats using Circular Queue.
- Automatically confirm waiting-list passengers when a seat becomes available.

##  Data Structures Used

| Data Structure | Application |
|---|---|
| Queue | Managing waiting-list passengers |
| Circular Queue | Managing available seats |
| Linked List | Storing confirmed passenger records |

##  Features

1. Book Railway Tickets.
2. Generate Unique PNR Numbers.
3. Cancel Confirmed Tickets.
4. Automatically Promote Waiting-list Passengers.
5. Display Confirmed Passengers.
6. Display Waiting-list Passengers.
7. Check Available Seats.
8. Console-Based Menu System.

##  System Configuration

- C Compiler (GCC or MinGW)
- Dev-C++ or Visual Studio Code
- Windows / Linux

##  How to Run

**Step 1:** Clone the repository.

```bash
git clone YOUR_GITHUB_REPOSITORY_LINK
```

**Step 2:** Open the project folder.

```bash
cd Railway-Reservation-System
```

**Step 3:** Compile the C program.

```bash
gcc railway.c -o railway
```

**Step 4:** Run the program.

Windows:

```bash
railway.exe
```

Linux:

```bash
./railway
```

##  Main Menu


================================
 RAILWAY RESERVATION SYSTEM
================================
1. Book Ticket
2. Cancel Ticket
3. Display Confirmed Passengers
4. Display Waiting List
5. Display Available Seats
6. Exit

Enter your choice:
```

## Example Output


Enter passenger name: Aashutosh

Ticket Confirmed!
PNR Number: 1001
Seat Number: 1

Available Seats: 9
```

##  DSA Concepts Explained

**1. Queue (FIFO)**

The first passenger added to the waiting list gets the first available cancelled seat.

**2. Circular Queue**

Available seat positions are managed using circular indexing to reuse array positions.

**3. Linked List**

Confirmed passenger information is stored dynamically using linked-list nodes.

##  Future Improvements

- Search Passenger by PNR.
- Cancel Waiting-list Tickets.
- File Handling for Permanent Data Storage.
- Multiple Train Management.
- Date and Destination Selection.
- Improved Input Validation.

##  Developed By

**Name:** Aashutosh Mishra  
**Branch:** Computer Science and Engineering (CSE)  
**Roll Number:** 25EACCS006

##  Academic Purpose

This project is developed for academic purposes to demonstrate the practical implementation of Queue, Circular Queue, and Linked List in C programming.



⭐ If you find this project useful, consider giving this repository a star!
