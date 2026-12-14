# The Blood Bank

A Blood Bank Management System developed in **C** as a university project, using fundamental data structures and algorithms.

## Project Overview

The project simulates the management of a hospital blood bank through four chapters, each introducing a different data structure and approach.

## Chapters

### Chapter 1 – The Fridge
- Manage blood bags using a singly linked list.
- Add and organize blood bags.
- Track blood groups and expiration periods.

### Chapter 2 – The Emergency Room
- Manage patients using a FIFO queue.
- Check blood group compatibility.
- Find and distribute the most suitable available blood bag.

### Chapter 3 – Optimized Fridge
- Organize blood bags into four separate lists according to blood group.
- Keep each list sorted by expiration time.
- Improve the efficiency of finding compatible blood bags.

### Chapter 4 – The Family Tree
- Represent family relationships using a binary tree structure.
- Explore family members recursively.
- Identify potentially compatible family donors.

## Technologies

- **Language:** C
- **Concepts:** Linked Lists, Queues, Trees, Recursion, Dynamic Memory Allocation, Pointers.

## Compilation and Execution

Using GCC:

```bash
gcc -Wall -Wextra -std=c11 Blood_Bank.c -o blood_bank
```

Run on Windows:

```bash
.\blood_bank.exe
```

Run on Linux:

```bash
./blood_bank
```

## Project Structure

```text
The-Blood-Bank/
├── Blood_Bank.c
├── README.md
└── .gitignore
```

## Academic Project

Developed as part of a university programming assignment.

